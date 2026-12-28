// This file Copyright © Mnemosyne LLC.
// It may be used under GPLv2 (SPDX: GPL-2.0-only), GPLv3 (SPDX: GPL-3.0-only),
// or any future license endorsed by Mnemosyne LLC.
// License text can be found in the licenses/ folder.

#pragma once

#ifndef __TRANSMISSION__
#error only libtransmission should #include this header.
#endif

#include <cstddef> // for size_t
#include <cstdint> // for intX_t, uintX_t
#include <functional> // for std::function
#include <memory> // for std::unique_ptr
#include <utility> // for std::pair
#include <vector>

#include <small/vector.hpp>

#include "libtransmission/transmission.h"

#include "libtransmission/block-info.h"
#include "libtransmission/values.h"

class tr_torrents;
struct tr_torrent;

class Cache
{
public:
    using BlockData = small::max_size_vector<uint8_t, tr_block_info::BlockSize>;
    using Memory = libtransmission::Values::Memory;

    Cache(tr_torrents const& torrents, Memory max_size);

    int set_limit(Memory max_size);

    // @return any error code from cacheTrim()
    int write_block(tr_torrent_id_t tor, tr_block_index_t block, std::unique_ptr<BlockData> writeme);

    int read_block(tr_torrent const& tor, tr_block_info::Location const& loc, size_t len, uint8_t* setme);

    // The torrent's blocks that are only in memory, i.e. would be lost in a crash.
    [[nodiscard]] std::vector<tr_block_index_t> unwritten_blocks(tr_torrent_id_t tor_id) const;

    // Gather the blocks covering `piece` into `out`: blocks still in the write cache come
    // from memory, and each run of blocks that isn't is read from disk in one call.
    // `out_begin_byte` is set to the torrent byte offset of out[0].
    // @return any error code from tr_ioRead()
    int read_piece(tr_torrent const& tor, tr_piece_index_t piece, std::vector<uint8_t>& out, uint64_t& out_begin_byte);

    // Keep data from a complete piece in memory so that peers' requests for it can be
    // served without going back to disk. `data` may be any run of blocks in the piece.
    void remember_reads(tr_torrent const& tor, tr_piece_index_t piece, std::vector<uint8_t> data, uint64_t data_begin_byte);

    int flush_torrent(tr_torrent_id_t tor_id);
    int flush_file(tr_torrent const& tor, tr_file_index_t file);

private:
    using Key = std::pair<tr_torrent_id_t, tr_block_index_t>;

    struct CacheBlock
    {
        Key key;
        std::unique_ptr<BlockData> buf;
    };

    using Blocks = std::vector<CacheBlock>;
    using CIter = Blocks::const_iterator;

    [[nodiscard]] static Key make_key(tr_torrent const& tor, tr_block_info::Location loc) noexcept;

    // Trims skip the blocks of a torrent that's gone or stopped with a local error.
    // A failed write leaves its blocks in the cache, and retrying them in every trim
    // would fail the other torrents' writes.
    [[nodiscard]] bool can_trim(tr_torrent_id_t tor_id) const;

    [[nodiscard]] bool span_is_in_completed_pieces(CIter const& begin, CIter const& end) const;

    [[nodiscard]] std::pair<CIter, CIter> find_biggest_span(CIter const& begin, CIter const& end) const;

    [[nodiscard]] static CIter find_span_end(CIter const& span_begin, CIter const& end) noexcept;

    // @return any error code from tr_ioWrite()
    [[nodiscard]] int write_contiguous(CIter const& begin, CIter const& end) const;

    // @return any error code from writeContiguous()
    [[nodiscard]] int flush_span(CIter const& begin, CIter const& end);

    // @return any error code from writeContiguous()
    [[nodiscard]] int flush_biggest();

    // @return any error code from writeContiguous()
    [[nodiscard]] int cache_trim();

    [[nodiscard]] static constexpr size_t get_max_blocks(Memory const max_size) noexcept
    {
        return max_size.base_quantity() / tr_block_info::BlockSize;
    }

    [[nodiscard]] CIter get_block(tr_torrent const& tor, tr_block_info::Location const& loc) noexcept;

    // --- read cache: runs of blocks from complete pieces, recently read or verified

    struct ReadCacheEntry
    {
        tr_torrent_id_t tor_id = {};
        tr_piece_index_t piece = {};
        uint64_t data_begin_byte = {}; // torrent byte offset of data[0]
        uint64_t piece_begin_byte = {};
        uint64_t piece_end_byte = {};
        std::vector<uint8_t> data;
        uint64_t last_used = {};
    };

    static constexpr size_t ReadCacheMaxBytes = size_t{ 32U } * 1024U * 1024U;
    // Largest span kept in the read cache. A verified piece bigger than this isn't kept,
    // since it would push out many smaller spans and peers may only want a bit of it.
    static constexpr size_t ReadCacheMaxEntryBytes = size_t{ 2U } * 1024U * 1024U;
    // On a read-cache miss, how far past the requested block to read.
    static constexpr size_t ReadAheadBytes = size_t{ 256U } * 1024U;

    // Gather blocks [begin_block, end_block) into `out`; see read_piece().
    int read_blocks(
        tr_torrent const& tor,
        tr_block_index_t begin_block,
        tr_block_index_t end_block,
        std::vector<uint8_t>& out,
        uint64_t& out_begin_byte);

    [[nodiscard]] bool read_from_read_cache(
        tr_torrent const& tor,
        tr_block_info::Location const& loc,
        size_t len,
        uint8_t* setme);
    void forget_reads(tr_torrent_id_t tor_id);
    void forget_reads(tr_torrent_id_t tor_id, tr_block_index_t block);
    void erase_read_entries_if(std::function<bool(ReadCacheEntry const&)> const& pred);

    std::vector<ReadCacheEntry> read_cache_;
    size_t read_cache_bytes_ = 0;
    uint64_t read_cache_clock_ = 0;

    tr_torrents const& torrents_;

    Blocks blocks_;
    size_t max_blocks_ = 0;

    mutable size_t disk_writes_ = 0;
    mutable size_t disk_write_bytes_ = 0;
    mutable size_t cache_writes_ = 0;
    mutable size_t cache_write_bytes_ = 0;

    static constexpr struct
    {
        [[nodiscard]] constexpr bool operator()(Key const& key, CacheBlock const& block) const
        {
            return key < block.key;
        }
        [[nodiscard]] constexpr bool operator()(CacheBlock const& block, Key const& key) const
        {
            return block.key < key;
        }
    } CompareCacheBlockByKey{};
};
