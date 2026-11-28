/*
 * A190494  Positions of 2 in A190491.
 * https://oeis.org/A190494
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190491(m) = 2, where A190491(m) =
 *            floor((3m+1)*sqrt(2)) - 3*floor(m*sqrt(2)) - 1 (found by a
 *            linear scan over m)
 * Range:     u8 n <= 86, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190494_fl(uint64_t m)
{
    /* floor(m*sqrt(2)) = floor(sqrt(2*m*m)) */
    unsigned __int128 x = (unsigned __int128)2 * m * m;
    uint64_t lo = 0, hi = 0xFFFFFFFFFFFFFFFFULL;
    if (m < 0x80000000ULL) hi = (uint64_t)3 * m;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2 + ((hi - lo) & 1);
        if ((unsigned __int128)mid * mid <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t m = 0;
    while (cnt < (uint64_t)n) {
        m++;
        uint64_t v = A190494_fl(3 * m + 1) - 3 * A190494_fl(m) - 1;
        if (v == 2) cnt++;
    }
    return (seq_t)m;
}
