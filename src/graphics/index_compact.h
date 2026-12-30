#ifndef TSFP_INDEX_COMPACT_H
#define TSFP_INDEX_COMPACT_H
/* Titles draw many small pieces out of one large shared vertex array: TSFP's
 * briefing room indexes ranges of 276,000 vertices a frame and uses 39,000.
 * List the vertices a draw uses, in ascending order, and renumber its indices
 * to match, so that only those are gathered, converted and uploaded. Triangle
 * order and every vertex's contents are unchanged. */
#include <stdint.h>
#include <string.h>
#ifdef _MSC_VER
#include <intrin.h>
#endif

static inline unsigned d3d8_lowest_bit(uint64_t bits)
{
#ifdef _MSC_VER
    unsigned long at;
    _BitScanForward64(&at, bits);
    return (unsigned)at;
#else
    return (unsigned)__builtin_ctzll(bits);
#endif
}

/* idx[0..count) lie in lo .. lo + range - 1, range <= 65536. `map` holds
 * `range` entries and `list` min(count, range). Returns the used vertices, or
 * 0 if an index left the range: guest memory is read once, here, so a change
 * since the caller measured it cannot reach past the tables. */
static inline uint32_t d3d8_compact_indices(const uint16_t *idx, uint32_t count, uint32_t lo,
                                            uint32_t range, uint16_t *out, uint16_t *list,
                                            uint16_t *map)
{
    uint64_t used[1024];
    uint32_t i, w, words = (range + 63u) / 64u, n = 0;

    memset(used, 0, words * sizeof used[0]);
    for (i = 0; i < count; i++) {
        uint32_t at = idx[i] - lo;
        if (at >= range)
            return 0;
        out[i] = (uint16_t)at;
        used[at >> 6] |= UINT64_C(1) << (at & 63u);
    }
    for (w = 0; w < words; w++) {
        uint64_t bits = used[w];
        while (bits) {
            uint32_t at = w * 64u + d3d8_lowest_bit(bits);
            map[at] = (uint16_t)n;
            list[n++] = (uint16_t)(lo + at);
            bits &= bits - 1u;
        }
    }
    for (i = 0; i < count; i++)
        out[i] = map[out[i]];
    return n;
}
#endif
