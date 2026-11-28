/*
 * A188035  Positions of 0 in A188034; complement of A188036.
 * https://oeis.org/A188035
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188034(m) = 0, where A188034(m) =
 *            floor(m*r) - floor((m-12)*r) - 19, r = (1+sqrt(5))/2; found by a
 *            linear scan using exact integer arithmetic
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(sqrt(x)) for 128-bit x, by binary search (result < 2^64 for x < 2^128) */
static uint64_t A188035_isqrt(unsigned __int128 x)
{
    uint64_t lo = 0, hi = UINT64_MAX;
    if (x < ((unsigned __int128)1 << 100)) hi = (uint64_t)1 << 50;
    while (lo < hi) {
        uint64_t mid = lo + ((hi - lo) >> 1) + 1;
        if ((unsigned __int128)mid * mid <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

/* floor(k*phi) for signed k */
static int64_t A188035_fphi(int64_t k)
{
    if (k >= 0) {
        uint64_t u = (uint64_t)k;
        uint64_t s = A188035_isqrt((unsigned __int128)5 * u * u);
        return (int64_t)(((unsigned __int128)u + s) >> 1);
    } else {
        uint64_t u = (uint64_t)(-k);
        uint64_t s = A188035_isqrt((unsigned __int128)5 * u * u);
        int64_t f = (int64_t)(((unsigned __int128)u + s) >> 1);
        return -(f + 1);
    }
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        int64_t v = A188035_fphi((int64_t)m) - A188035_fphi((int64_t)m - 12) - 19;
        if (v == 0) count++;
    }
    return (seq_t)m;
}
