/*
 * A188301  Positions of 0 in A188300; complement of A188302.
 * https://oeis.org/A188301
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A188300, where A188300(m) =
 *            floor(m/sqrt2) - floor((m-3)/sqrt2) - 2; found by a linear scan
 *            with exact integer floor(m/sqrt2)
 * Range:     u8 n <= 225, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188301_fl(uint64_t m)
{
    uint64_t lo = 0, hi = m;
    unsigned __int128 half = ((unsigned __int128)m * m) >> 1;
    while (lo < hi) {
        uint64_t mid = lo + ((hi - lo + 1) >> 1);
        if ((unsigned __int128)mid * mid <= half)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

static int A188301_val(uint64_t m)
{
    int64_t fn = (int64_t)A188301_fl(m);
    int64_t v;
    if (m >= 3) {
        v = fn - (int64_t)A188301_fl(m - 3) - 2;
    } else {
        v = fn + (int64_t)A188301_fl(3 - m) - 1;
    }
    return (int)v;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A188301_val(m) == 0)
            count++;
    }
    return (seq_t)m;
}
