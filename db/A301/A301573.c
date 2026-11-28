/*
 * A301573  Distance to nearest perfect power n^k, k>=2 (A001597).
 * https://oeis.org/A301573
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = distance from n to the nearest perfect power (1, 4, 8, 9, 16, ...)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t cpow(uint64_t x, uint64_t k, uint64_t cap)    /* x^k, capped at cap */
{
    unsigned __int128 r = 1;
    for (uint64_t i = 0; i < k; i++) { r *= x; if (r > cap) return cap; }
    return (uint64_t)r;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, best = N >= 1 ? N - 1 : 1;          /* distance to 1 = 1^k */
    for (uint64_t k = 2; k < 64; k++) {
        uint64_t lo = 1, hi = N > 1 ? N : 1;
        while (lo < hi) { uint64_t mid = lo + (hi - lo + 1) / 2; if (cpow(mid, k, N + 1) <= N) lo = mid; else hi = mid - 1; }
        uint64_t below = cpow(lo, k, UINT64_MAX), above = cpow(lo + 1, k, UINT64_MAX);
        if (below <= N && N - below < best) best = N - below;
        if (above >= N && above - N < best) best = above - N;
        if (((uint64_t)1 << (k > 62 ? 62 : k)) > 2 * N + 2) break;
    }
    return (seq_t)best;
}
