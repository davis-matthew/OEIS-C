/*
 * A268234  Partial sums of A047999.
 * https://oeis.org/A268234
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A047999(i); full rows j<r contribute
 *            2^popcount(j), the last partial row counts k<=K with k a submask
 *            of r
 * Range:     u8 n <= 631, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A268234_isqrt(unsigned __int128 x) {
    uint64_t low = 0, high = (uint64_t)1 << 35;
    while (low < high) {
        uint64_t mid = (low + high + 1) >> 1;
        if ((unsigned __int128)mid * mid <= x) low = mid;
        else high = mid - 1;
    }
    return low;
}

seq_t a(idx_t n) {
    unsigned __int128 x = (unsigned __int128)1 + (unsigned __int128)8 * n;
    uint64_t m = A268234_isqrt(x);
    uint64_t r = (m - 1) >> 1;
    uint64_t tri = (uint64_t)(((unsigned __int128)r * (r + 1)) >> 1);
    uint64_t K = (uint64_t)n - tri;

    /* sum over rows j < r of 2^popcount(j) */
    seq_t total = 0;
    int c = 0;
    for (int b = 63; b >= 0; b--) {
        if ((r >> b) & 1) {
            seq_t t = 1;
            for (int i = 0; i < c; i++) t *= 2;
            for (int i = 0; i < b; i++) t *= 3;
            total += t;
            c++;
        }
    }

    /* count submasks k of r with k <= K */
    int popbelow = c; /* popcount of r bits below current, start with all */
    int tight = 1;
    for (int b = 63; b >= 0 && tight; b--) {
        int rb = (int)((r >> b) & 1);
        int kb = (int)((K >> b) & 1);
        if (rb) popbelow--;
        if (kb) {
            seq_t t = 1;
            for (int i = 0; i < popbelow; i++) t *= 2;
            total += t;
            if (!rb) tight = 0;
        }
    }
    if (tight) total += 1;
    return total;
}
