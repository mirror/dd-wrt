// This file Copyright © Mnemosyne LLC.
// It may be used under GPLv2 (SPDX: GPL-2.0-only), GPLv3 (SPDX: GPL-3.0-only),
// or any future license endorsed by Mnemosyne LLC.
// License text can be found in the licenses/ folder.

#include <algorithm>
#include <cstddef> // size_t
#include <cstdint> // uint64_t
#include <future>
#include <memory>
#include <random>
#include <string_view>
#include <tuple> // std::ignore
#include <type_traits> // std::invoke_result_t
#include <utility>
#include <vector>

#include <libtransmission/transmission.h>

#include <libtransmission/bitfield.h>
#include <libtransmission/block-info.h>
#include <libtransmission/cache.h>
#include <libtransmission/crypto-utils.h>
#include <libtransmission/makemeta.h>
#include <libtransmission/quark.h>
#include <libtransmission/torrent.h>
#include <libtransmission/torrent-ctor.h>
#include <libtransmission/tr-strbuf.h>
#include <libtransmission/values.h>
#include <libtransmission/variant.h>

#include "gtest/gtest.h"
#include "test-fixtures.h"

using namespace std::literals;

namespace libtransmission::test
{

class CacheTest : public SessionTest
{
protected:
    static auto constexpr MaxBlocks = tr_block_index_t{ 4U };

    // Cache writes can stop torrents, so they must run in the session thread.
    template<typename Func>
    auto runInSessionThread(Func const& func)
    {
        auto promise = std::promise<std::invoke_result_t<Func>>{};
        auto future = promise.get_future();
        session_->run_in_session_thread([&promise, &func]() { promise.set_value(func()); });
        return future.get();
    }

    void SetUp() override
    {
        SessionTest::SetUp();

#ifdef _WIN32
        // addUnwritableTorrent() can't make writes fail on Windows,
        // which reports the failed folder creation as success (#9072).
        GTEST_SKIP();
#endif

        auto const limit = Cache::Memory{ uint64_t{ MaxBlocks } * tr_block_info::BlockSize, Cache::Memory::Units::Bytes };
        EXPECT_EQ(0, runInSessionThread([this, limit]() { return session_->cache->set_limit(limit); }));
    }

    // Adds a paused torrent whose writes all fail:
    // a regular file sits where its download folder's parent should be.
    [[nodiscard]] tr_torrent* addUnwritableTorrent()
    {
        auto const not_a_folder = tr_pathbuf{ sandboxDir(), "/not-a-folder"sv };
        createFileWithContents(not_a_folder, "x"sv);

        auto* const ctor = tr_ctorNew(session_);
        EXPECT_TRUE(ctor->set_metainfo_from_file(tr_pathbuf{ LIBTRANSMISSION_TEST_ASSETS_DIR, "/perfect-pieces.torrent"sv }));
        tr_ctorSetPaused(ctor, TR_FORCE, true);
        tr_ctorSetDownloadDir(ctor, TR_FORCE, tr_pathbuf{ not_a_folder, "/Downloads"sv });
        auto* const tor = createTorrentAndWaitForVerifyDone(ctor);
        tr_ctorFree(ctor);
        return tor;
    }

    [[nodiscard]] int writeBlock(tr_torrent const* const tor, tr_block_index_t const block)
    {
        return runInSessionThread(
            [this, tor, block]()
            {
                auto buf = std::make_unique<Cache::BlockData>(tor->block_size(block));
                return session_->cache->write_block(tor->id(), block, std::move(buf));
            });
    }
};

// What a new launch would believe after a crash: the saved `blocks` and `pieces` bitfields.
struct SavedProgress
{
    tr_bitfield blocks;
    tr_bitfield checked;
};

[[nodiscard]] SavedProgress loadSavedProgress(tr_torrent const* const tor)
{
    auto ret = SavedProgress{ tr_bitfield{ tor->block_count() }, tr_bitfield{ tor->piece_count() } };
    auto const load = [](tr_bitfield& tgt, std::string_view const raw)
    {
        if (raw == "all"sv)
        {
            tgt.set_has_all();
        }
        else if (raw != "none"sv)
        {
            tgt.set_raw(reinterpret_cast<uint8_t const*>(std::data(raw)), std::size(raw));
        }
    };

    auto const var = tr_variant_serde::benc().parse_file(tor->resume_file());
    EXPECT_TRUE(var);
    if (auto const* const map = var ? var->get_if<tr_variant::Map>() : nullptr; map != nullptr)
    {
        if (auto const* const prog = map->find_if<tr_variant::Map>(TR_KEY_progress); prog != nullptr)
        {
            load(ret.blocks, prog->value_if<std::string_view>(TR_KEY_blocks).value_or("none"sv));
            load(ret.checked, prog->value_if<std::string_view>(TR_KEY_pieces).value_or("none"sv));
        }
    }
    return ret;
}

TEST_F(CacheTest, resumeFileOmitsBlocksThatAreNotOnDisk)
{
    auto* const tor = zeroTorrentInit(ZeroTorrentState::NoFiles);
    auto const [begin, end] = tor->block_span_for_piece(0);
    ASSERT_LE(end - begin, MaxBlocks);

    // download a whole piece. It fits in the write cache, so nothing is written yet
    for (auto block = begin; block < end; ++block)
    {
        EXPECT_EQ(0, writeBlock(tor, block));
        runInSessionThread(
            [tor, block]()
            {
                tor->on_block_received(block);
                return 0;
            });
    }
    EXPECT_TRUE(tor->has_piece(0));

    auto const save = [this, tor]()
    {
        runInSessionThread(
            [tor]()
            {
                tor->save_resume_file();
                return 0;
            });
    };

    save();
    auto saved = loadSavedProgress(tor);
    EXPECT_EQ(0U, saved.blocks.count());
    EXPECT_FALSE(saved.checked.test(0));

    // once the blocks are written, the next periodic save must pick them up
    // even if nothing else about the torrent changed
    EXPECT_EQ(0, runInSessionThread([this, tor]() { return session_->cache->flush_torrent(tor->id()); }));
    save();
    saved = loadSavedProgress(tor);
    EXPECT_EQ(end - begin, saved.blocks.count());
    EXPECT_TRUE(saved.checked.test(0));
}

TEST_F(CacheTest, readBlockReturnsTheRightBytes)
{
    // seed a file with random contents
    auto contents = std::vector<char>(size_t{ 3U } * 1024U * 1024U + 12345U);
    auto rng = std::mt19937{ 42U }; // NOLINT(cert-msc51-cpp)
    std::generate(std::begin(contents), std::end(contents), [&rng]() { return static_cast<char>(rng()); });
    auto const filename = tr_pathbuf{ tr_sessionGetDownloadDir(session_), "/random"sv };
    createFileWithContents(filename, std::data(contents), std::size(contents));

    auto builder = tr_metainfo_builder{ filename.sv() };
    EXPECT_TRUE(builder.set_piece_size(512U * 1024U));
    ASSERT_FALSE(builder.make_checksums().get());
    auto const benc = builder.benc();
    auto* const ctor = tr_ctorNew(session_);
    EXPECT_TRUE(tr_ctorSetMetainfo(ctor, std::data(benc), std::size(benc), nullptr));
    tr_ctorSetPaused(ctor, TR_FORCE, true);
    auto* const tor = createTorrentAndWaitForVerifyDone(ctor);
    tr_ctorFree(ctor);
    ASSERT_NE(nullptr, tor);
    ASSERT_TRUE(tor->has_all());

    auto const read_matches = [this, tor, &contents](uint64_t const byte, size_t const len)
    {
        return runInSessionThread(
            [this, tor, &contents, byte, len]()
            {
                auto buf = std::vector<uint8_t>(len);
                return session_->cache->read_block(*tor, tor->byte_loc(byte), len, std::data(buf)) == 0 &&
                    std::equal(
                           std::begin(buf),
                           std::end(buf),
                           std::begin(contents) + byte,
                           [](uint8_t a, char b) { return a == static_cast<uint8_t>(b); });
            });
    };

    for (int i = 0; i < 4000; ++i)
    {
        // sometimes rewrite a block, so that the write cache holds some of what is read
        if (i % 7 == 0)
        {
            auto const block = static_cast<tr_block_index_t>(rng() % tor->block_count());
            auto const* const src = std::data(contents) + tor->block_loc(block).byte;
            auto data = std::make_unique<Cache::BlockData>(tor->block_size(block));
            std::copy_n(src, std::size(*data), std::begin(*data));
            EXPECT_EQ(
                0,
                runInSessionThread([this, tor, block, &data]()
                                   { return session_->cache->write_block(tor->id(), block, std::move(data)); }));
        }

        // peers may ask for any range inside a piece, not just whole aligned blocks
        auto const piece = static_cast<tr_piece_index_t>(rng() % tor->piece_count());
        auto const [piece_begin, piece_end] = tor->block_info().byte_span_for_piece(piece);
        auto const byte = piece_begin + rng() % (piece_end - piece_begin);
        auto const max_len = std::min<uint64_t>(tr_block_info::BlockSize, piece_end - byte);
        auto const len = static_cast<size_t>(1U + rng() % max_len);
        ASSERT_TRUE(read_matches(byte, len)) << "byte " << byte << " len " << len;
    }
}

TEST_F(CacheTest, writeErrorDoesNotFailOtherTorrents)
{
    auto* const bad = addUnwritableTorrent();
    auto* const good = zeroTorrentInit(ZeroTorrentState::NoFiles);

    // overfill the cache with blocks that can't be saved.
    // the failed flush stops their torrent with an error.
    for (tr_block_index_t block = 0; block < MaxBlocks; ++block)
    {
        EXPECT_EQ(0, writeBlock(bad, block));
    }
    EXPECT_NE(0, writeBlock(bad, MaxBlocks));
    EXPECT_EQ(TR_STAT_LOCAL_ERROR, runInSessionThread([bad]() { return bad->error().error_type(); }));

    for (tr_block_index_t block = 0; block < MaxBlocks * 2U; ++block)
    {
        EXPECT_EQ(0, writeBlock(good, block)) << "block " << block;
    }
}

TEST_F(CacheTest, writeErrorFailsAnotherTorrentOnlyOnce)
{
    auto* const bad = addUnwritableTorrent();
    auto* const good = zeroTorrentInit(ZeroTorrentState::NoFiles);

    // fill the cache with blocks that can't be saved; nothing has tried to save them yet
    for (tr_block_index_t block = 0; block < MaxBlocks; ++block)
    {
        EXPECT_EQ(0, writeBlock(bad, block));
    }

    // the trim this write triggers tries to save bad's blocks, so it can fail
    std::ignore = writeBlock(good, 0U);
    EXPECT_EQ(TR_STAT_LOCAL_ERROR, runInSessionThread([bad]() { return bad->error().error_type(); }));

    for (tr_block_index_t block = 1U; block < MaxBlocks * 2U; ++block)
    {
        EXPECT_EQ(0, writeBlock(good, block)) << "block " << block;
    }
}

TEST_F(CacheTest, writeErrorStopsRunningTorrentWithLocalError)
{
    auto* const bad = addUnwritableTorrent();
    auto* const good = zeroTorrentInit(ZeroTorrentState::NoFiles);

    // a running torrent with an earlier local error, e.g. a resume file that couldn't be saved
    EXPECT_TRUE(tr_torrentSetTrackerList(bad, "")); // stay off the network
    tr_torrentStartNow(bad);
    runInSessionThread(
        [bad]()
        {
            bad->error().set_local_error("Unable to save resume file");
            return 0;
        });

    for (tr_block_index_t block = 0; block < MaxBlocks; ++block)
    {
        EXPECT_EQ(0, writeBlock(bad, block));
    }
    EXPECT_NE(0, writeBlock(bad, MaxBlocks));
    EXPECT_FALSE(runInSessionThread([bad]() { return bad->is_running(); }));

    for (tr_block_index_t block = 0; block < MaxBlocks * 2U; ++block)
    {
        EXPECT_EQ(0, writeBlock(good, block)) << "block " << block;
    }
}

TEST_F(CacheTest, removedTorrentDoesNotFailOtherTorrents)
{
    auto* const bad = addUnwritableTorrent();
    auto* const good = zeroTorrentInit(ZeroTorrentState::NoFiles);

    // fill the cache with blocks that can't be saved, then remove their torrent
    for (tr_block_index_t block = 0; block < MaxBlocks; ++block)
    {
        EXPECT_EQ(0, writeBlock(bad, block));
    }
    auto const bad_id = tr_torrentId(bad);
    EXPECT_TRUE(runInSessionThread(
        [this, bad, bad_id]()
        {
            tr_torrentRemove(bad, false, nullptr, nullptr);
            return session_->torrents().get(bad_id) == nullptr;
        }));

    for (tr_block_index_t block = 0; block < MaxBlocks * 2U; ++block)
    {
        EXPECT_EQ(0, writeBlock(good, block)) << "block " << block;
    }
}

} // namespace libtransmission::test
