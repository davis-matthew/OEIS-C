/*
 * A187970  Positions of 0 in A187969; complement of A187971.
 * https://oeis.org/A187970
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((m+3)*sqrt(2)) - floor(m*sqrt(2))
 *            - 4 = 0 (A187969(m) = 0); computed by scanning m and counting
 * Range:     u8 n <= 193, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A187970_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 4294967295ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        uint64_t f1 = A187970_isqrt(2ULL * m * m);
        uint64_t f2 = A187970_isqrt(2ULL * (m + 3) * (m + 3));
        if (f2 - f1 == 4ULL) count++;
    }
    return (seq_t)m;
}
