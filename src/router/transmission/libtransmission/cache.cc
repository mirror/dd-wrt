// This file Copyright © Mnemosyne LLC.
// It may be used under GPLv2 (SPDX: GPL-2.0-only), GPLv3 (SPDX: GPL-3.0-only),
// or any future license endorsed by Mnemosyne LLC.
// License text can be found in the licenses/ folder.

#include <algorithm>
#include <cerrno> // EINVAL
#include <cstddef>
#include <cstdint> // uint8_t
#include <iterator> // std::distance(), std::next(), std::prev()
#include <memory>
#include <numeric> // std::accumulate()
#include <optional>
#include <utility> // std::make_pair()
#include <vector>

#include <fmt/format.h>

#include "libtransmission/transmission.h"

#include "libtransmission/cache.h"
#include "libtransmission/inout.h"
#include "libtransmission/log.h"
#include "libtransmission/torrent.h"
#include "libtransmission/torrents.h"
#include "libtransmission/tr-assert.h"

Cache::Key Cache::make_key(tr_torrent const& tor, tr_block_info::Location const loc) noexcept
{
    return std::make_pair(tor.id(), loc.block);
}

Cache::CIter Cache::find_span_end(CIter const& span_begin, CIter const& end) noexcept
{
    static constexpr auto NotAdjacent = [](CacheBlock const& block1, CacheBlock const& block2)
    {
        return block1.key.first != block2.key.first || block1.key.second + 1 != block2.key.second;
    };
    auto const span_end = std::adjacent_find(span_begin, end, NotAdjacent);
    return span_end == end ? end : std::next(span_end);
}

bool Cache::can_trim(tr_torrent_id_t const tor_id) const
{
    auto const* const tor = torrents_.get(tor_id);
    return tor != nullptr && (tor->is_running() || tor->error().error_type() != TR_STAT_LOCAL_ERROR);
}

// Whether every block in [begin, end) belongs to a piece the torrent already has.
bool Cache::span_is_in_completed_pieces(CIter const& begin, CIter const& end) const
{
    auto const* const tor = torrents_.get(begin->key.first);
    if (tor == nullptr)
    {
        return false;
    }

    auto const last_block = std::prev(end)->key.second;
    auto const first_piece = tor->block_loc(begin->key.second).piece;
    auto const last_loc = tor->block_loc(last_block);
    auto const last_piece = tor->byte_loc(last_loc.byte + tor->block_size(last_block) - 1U).piece;

    // pieces strictly between first_piece and last_piece are fully covered by the span
    return tor->has_piece(first_piece) && tor->has_piece(last_piece);
}

// Pick the span to flush next.
//
// Prefer the biggest span made only of completed pieces. Flushing blocks of a piece that
// is still downloading means that, once the piece completes, the whole piece has to be
// read back from disk to be hash-checked -- and "biggest span" tends to be exactly the
// piece that is about to complete. On slow or network storage that read-back costs as
// much as the write did. Fall back to the biggest span of any kind.
std::pair<Cache::CIter, Cache::CIter> Cache::find_biggest_span(CIter const& begin, CIter const& end) const
{
    auto biggest_begin = begin;
    auto biggest_end = begin;
    auto biggest_len = std::distance(biggest_begin, biggest_end);
    auto biggest_done = false;

    for (auto span_begin = begin; span_begin < end;)
    {
        auto span_end = find_span_end(span_begin, end);

        if (can_trim(span_begin->key.first))
        {
            auto const len = std::distance(span_begin, span_end);
            auto const done = span_is_in_completed_pieces(span_begin, span_end);
            if ((done && !biggest_done) || (done == biggest_done && len > biggest_len))
            {
                biggest_begin = span_begin;
                biggest_end = span_end;
                biggest_len = len;
                biggest_done = done;
            }
        }

        span_begin = span_end;
    }

    return { biggest_begin, biggest_end };
}

int Cache::write_contiguous(CIter const& begin, CIter const& end) const
{
    // The most common case without an extra data copy.
    auto const* out = std::data(*begin->buf);
    auto outlen = std::size(*begin->buf);

    // Contiguous area to join more than one block, if any.
    auto buf = std::vector<uint8_t>{};

    if (end - begin > 1)
    {
        // copy blocks into contiguous memory
        auto const buflen = std::accumulate(
            begin,
            end,
            size_t{},
            [](size_t sum, auto const& block) { return sum + std::size(*block.buf); });
        buf.resize(buflen);
        auto* walk = std::data(buf);
        for (auto iter = begin; iter != end; ++iter)
        {
            TR_ASSERT(begin->key.first == iter->key.first);
            TR_ASSERT(begin->key.second + std::distance(begin, iter) == iter->key.second);
            walk = std::copy_n(std::data(*iter->buf), std::size(*iter->buf), walk);
        }
        TR_ASSERT(std::data(buf) + std::size(buf) == walk);
        out = std::data(buf);
        outlen = std::size(buf);
    }

    // save it
    auto const& [torrent_id, block] = begin->key;
    auto* const tor = torrents_.get(torrent_id);
    if (tor == nullptr)
    {
        return EINVAL;
    }

    auto const loc = tor->block_loc(block);

    if (auto const err = tr_ioWrite(*tor, loc, outlen, out); err != 0)
    {
        return err;
    }

    ++disk_writes_;
    disk_write_bytes_ += outlen;
    return {};
}

int Cache::set_limit(Memory const max_size)
{
    max_blocks_ = get_max_blocks(max_size);
    tr_logAddDebug(fmt::format("Maximum cache size set to {} ({} blocks)", max_size.to_string(), max_blocks_));

    return cache_trim();
}

Cache::Cache(tr_torrents const& torrents, Memory const max_size)
    : torrents_{ torrents }
    , max_blocks_{ get_max_blocks(max_size) }
{
}

// ---

int Cache::write_block(tr_torrent_id_t const tor_id, tr_block_index_t const block, std::unique_ptr<BlockData> writeme)
{
    forget_reads(tor_id, block);

    if (max_blocks_ == 0U)
    {
        TR_ASSERT(std::empty(blocks_));

        // Bypass cache. This may be helpful for those whose filesystem
        // already has a cache layer for the very purpose of this cache
        // https://github.com/transmission/transmission/pull/5668
        auto* const tor = torrents_.get(tor_id);
        return tor == nullptr ? EINVAL : tr_ioWrite(*tor, tor->block_loc(block), std::size(*writeme), std::data(*writeme));
    }

    auto const key = Key{ tor_id, block };
    auto iter = std::lower_bound(std::begin(blocks_), std::end(blocks_), key, CompareCacheBlockByKey);
    if (iter == std::end(blocks_) || iter->key != key)
    {
        iter = blocks_.emplace(iter);
        iter->key = key;
    }

    iter->buf = std::move(writeme);

    ++cache_writes_;
    cache_write_bytes_ += std::size(*iter->buf);

    return cache_trim();
}

Cache::CIter Cache::get_block(tr_torrent const& tor, tr_block_info::Location const& loc) noexcept
{
    if (auto const [begin, end] = std::equal_range(
            std::begin(blocks_),
            std::end(blocks_),
            make_key(tor, loc),
            CompareCacheBlockByKey);
        begin < end)
    {
        return begin;
    }

    return std::end(blocks_);
}

std::vector<tr_block_index_t> Cache::unwritten_blocks(tr_torrent_id_t const tor_id) const
{
    auto ret = std::vector<tr_block_index_t>{};
    for (auto iter = std::lower_bound(
             std::begin(blocks_),
             std::end(blocks_),
             Key{ tor_id, tr_block_index_t{} },
             CompareCacheBlockByKey);
         iter != std::end(blocks_) && iter->key.first == tor_id;
         ++iter)
    {
        ret.push_back(iter->key.second);
    }
    return ret;
}

int Cache::read_block(tr_torrent const& tor, tr_block_info::Location const& loc, size_t len, uint8_t* setme)
{
    // A request can start mid-block and run into the next one; read_blocks() handles that.
    if (auto const iter = get_block(tor, loc); iter != std::end(blocks_) && loc.block_offset + len <= std::size(*iter->buf))
    {
        std::copy_n(std::begin(*iter->buf) + loc.block_offset, len, setme);
        return {};
    }

    if (read_from_read_cache(tor, loc, len, setme))
    {
        return {};
    }

    // Peers usually request several consecutive blocks of a piece, so on a miss read a bit
    // ahead (up to ReadAheadBytes, within the same complete piece) and keep it, instead of
    // going to disk for every block. On network volumes each disk read is a round trip to
    // the server. Reading whole pieces instead would waste most of the read for torrents
    // with large pieces, since a peer often takes only a few blocks of a piece at a time.
    auto const piece = loc.piece;
    if (piece < tor.piece_count() && tor.has_piece(piece))
    {
        auto const [piece_begin, piece_end] = tor.block_info().byte_span_for_piece(piece);
        if (loc.byte >= piece_begin && loc.byte + len <= piece_end)
        {
            auto const want_end = std::min<uint64_t>(piece_end, loc.byte + std::max<uint64_t>(len, ReadAheadBytes));
            auto const begin_block = loc.block;
            auto const end_block = tor.byte_loc(want_end - 1U).block + 1U;

            auto data = std::vector<uint8_t>{};
            auto data_begin_byte = uint64_t{};
            if (auto const err = read_blocks(tor, begin_block, end_block, data, data_begin_byte); err != 0)
            {
                return err;
            }

            std::copy_n(std::data(data) + (loc.byte - data_begin_byte), len, setme);
            remember_reads(tor, piece, std::move(data), data_begin_byte);
            return {};
        }
    }

    return tr_ioRead(tor, loc, len, setme);
}

int Cache::read_piece(tr_torrent const& tor, tr_piece_index_t const piece, std::vector<uint8_t>& out, uint64_t& out_begin_byte)
{
    auto const [begin_block, end_block] = tor.block_span_for_piece(piece);
    return read_blocks(tor, begin_block, end_block, out, out_begin_byte);
}

int Cache::read_blocks(
    tr_torrent const& tor,
    tr_block_index_t const begin_block,
    tr_block_index_t const end_block,
    std::vector<uint8_t>& out,
    uint64_t& out_begin_byte)
{
    auto const last_block = end_block - 1U;
    auto const span_begin_byte = tor.block_loc(begin_block).byte;
    auto const span_end_byte = tor.block_loc(last_block).byte + tor.block_size(last_block);

    out.assign(span_end_byte - span_begin_byte, uint8_t{});
    out_begin_byte = span_begin_byte;
    auto const dest = [&](tr_block_info::Location const& loc)
    {
        return std::data(out) + (loc.byte - span_begin_byte);
    };

    auto run_begin = std::optional<tr_block_index_t>{};
    auto const read_run = [&](tr_block_index_t const run_end) -> int
    {
        if (!run_begin)
        {
            return 0;
        }

        auto const loc = tor.block_loc(*run_begin);
        auto const len = tor.block_loc(run_end - 1U).byte + tor.block_size(run_end - 1U) - loc.byte;
        run_begin.reset();
        return tr_ioRead(tor, loc, len, dest(loc));
    };

    for (auto block = begin_block; block < end_block; ++block)
    {
        auto const loc = tor.block_loc(block);
        auto const iter = get_block(tor, loc);
        if (iter == std::end(blocks_))
        {
            if (!run_begin)
            {
                run_begin = block;
            }
            continue;
        }

        if (auto const err = read_run(block); err != 0)
        {
            return err;
        }

        std::copy_n(std::begin(*iter->buf), tor.block_size(block), dest(loc));
    }

    return read_run(end_block);
}

void Cache::remember_reads(
    tr_torrent const& tor,
    tr_piece_index_t const piece,
    std::vector<uint8_t> data,
    uint64_t const data_begin_byte)
{
    auto const size = std::size(data);
    if (size == 0U || size > ReadCacheMaxEntryBytes || size > ReadCacheMaxBytes)
    {
        return;
    }

    // replace cached spans of this piece that overlap the new one
    auto const tor_id = tor.id();
    auto const data_end_byte = data_begin_byte + size;
    erase_read_entries_if(
        [tor_id, piece, data_begin_byte, data_end_byte](ReadCacheEntry const& entry)
        {
            auto const entry_end = entry.data_begin_byte + std::size(entry.data);
            return entry.tor_id == tor_id && entry.piece == piece && entry.data_begin_byte < data_end_byte &&
                data_begin_byte < entry_end;
        });

    // evict least-recently-used entries until the new one fits
    while (!std::empty(read_cache_) && read_cache_bytes_ + size > ReadCacheMaxBytes)
    {
        auto const lru = std::min_element(
            std::begin(read_cache_),
            std::end(read_cache_),
            [](ReadCacheEntry const& a, ReadCacheEntry const& b) { return a.last_used < b.last_used; });
        read_cache_bytes_ -= std::size(lru->data);
        read_cache_.erase(lru);
    }

    auto const [piece_begin, piece_end] = tor.block_info().byte_span_for_piece(piece);
    auto entry = ReadCacheEntry{};
    entry.tor_id = tor_id;
    entry.piece = piece;
    entry.data_begin_byte = data_begin_byte;
    entry.piece_begin_byte = piece_begin;
    entry.piece_end_byte = piece_end;
    entry.data = std::move(data);
    entry.last_used = ++read_cache_clock_;
    read_cache_.emplace_back(std::move(entry));
    read_cache_bytes_ += size;
}

bool Cache::read_from_read_cache(
    tr_torrent const& tor,
    tr_block_info::Location const& loc,
    size_t const len,
    uint8_t* const setme)
{
    auto const tor_id = tor.id();
    for (auto iter = std::begin(read_cache_); iter != std::end(read_cache_); ++iter)
    {
        auto const span_begin = std::max(iter->piece_begin_byte, iter->data_begin_byte);
        auto const span_end = std::min(iter->piece_end_byte, iter->data_begin_byte + std::size(iter->data));
        if (iter->tor_id != tor_id || loc.byte < span_begin || loc.byte + len > span_end)
        {
            continue;
        }

        // e.g. a verify found the piece to be corrupt: the cached data can't be trusted
        if (!tor.has_piece(iter->piece))
        {
            read_cache_bytes_ -= std::size(iter->data);
            read_cache_.erase(iter);
            return false;
        }

        std::copy_n(std::data(iter->data) + (loc.byte - iter->data_begin_byte), len, setme);
        iter->last_used = ++read_cache_clock_;
        return true;
    }

    return false;
}

void Cache::erase_read_entries_if(std::function<bool(ReadCacheEntry const&)> const& pred)
{
    auto const new_end = std::remove_if(std::begin(read_cache_), std::end(read_cache_), pred);
    for (auto iter = new_end; iter != std::end(read_cache_); ++iter)
    {
        read_cache_bytes_ -= std::size(iter->data);
    }
    read_cache_.erase(new_end, std::end(read_cache_));
}

void Cache::forget_reads(tr_torrent_id_t const tor_id)
{
    if (!std::empty(read_cache_))
    {
        erase_read_entries_if([tor_id](ReadCacheEntry const& entry) { return entry.tor_id == tor_id; });
    }
}

// Drop cached reads that overlap a block that is being (re)written.
void Cache::forget_reads(tr_torrent_id_t const tor_id, tr_block_index_t const block)
{
    if (std::empty(read_cache_))
    {
        return;
    }

    auto const* const tor = torrents_.get(tor_id);
    if (tor == nullptr)
    {
        forget_reads(tor_id);
        return;
    }

    auto const begin = tor->block_loc(block).byte;
    auto const end = begin + tor->block_size(block);
    erase_read_entries_if(
        [tor_id, begin, end](ReadCacheEntry const& entry)
        {
            auto const entry_end = entry.data_begin_byte + std::size(entry.data);
            return entry.tor_id == tor_id && begin < entry_end && entry.data_begin_byte < end;
        });
}

// ---

int Cache::flush_span(CIter const& begin, CIter const& end)
{
    for (auto span_begin = begin; span_begin < end;)
    {
        auto const span_end = find_span_end(span_begin, end);

        if (auto const err = write_contiguous(span_begin, span_end); err != 0)
        {
            return err;
        }

        span_begin = span_end;
    }

    blocks_.erase(begin, end);
    return {};
}

int Cache::flush_file(tr_torrent const& tor, tr_file_index_t const file)
{
    auto const tor_id = tor.id();
    forget_reads(tor_id);
    auto const [block_begin, block_end] = tor.block_span_for_file(file);

    return flush_span(
        std::lower_bound(std::begin(blocks_), std::end(blocks_), std::make_pair(tor_id, block_begin), CompareCacheBlockByKey),
        std::lower_bound(std::begin(blocks_), std::end(blocks_), std::make_pair(tor_id, block_end), CompareCacheBlockByKey));
}

int Cache::flush_torrent(tr_torrent_id_t const tor_id)
{
    forget_reads(tor_id);
    return flush_span(
        std::lower_bound(std::begin(blocks_), std::end(blocks_), std::make_pair(tor_id, 0), CompareCacheBlockByKey),
        std::lower_bound(std::begin(blocks_), std::end(blocks_), std::make_pair(tor_id + 1, 0), CompareCacheBlockByKey));
}

int Cache::flush_biggest()
{
    auto const [begin, end] = find_biggest_span(std::begin(blocks_), std::end(blocks_));

    if (begin == end) // nothing to flush
    {
        return 0;
    }

    if (auto const err = write_contiguous(begin, end); err != 0)
    {
        return err;
    }

    blocks_.erase(begin, end);
    return 0;
}

int Cache::cache_trim()
{
    while (std::size(blocks_) > max_blocks_)
    {
        auto const n_blocks = std::size(blocks_);

        // also stop when only blocks that trims skip are left
        if (auto const err = flush_biggest(); err != 0 || std::size(blocks_) == n_blocks)
        {
            return err;
        }
    }

    return 0;
}
