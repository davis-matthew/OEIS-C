/*
 * A190490  Positions of 2 in A190487.
 * https://oeis.org/A190490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that floor(3*k*sqrt(2)) - 3*floor(k*sqrt(2))
 *            = 2 (A190487(k)=2); found by a linear search
 * Range:     u8 n <= 85, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190490_isqrt(__uint128_t x)
{
    uint64_t lo = 0;
    uint64_t hi = (uint64_t)1 << 63;
    while (lo < hi) {
        uint64_t mid = lo + ((hi - lo + 1) >> 1);
        if ((__uint128_t)mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (1) {
        m++;
        __uint128_t p1 = (__uint128_t)2 * m * m;
        __uint128_t p2 = (__uint128_t)18 * m * m;
        uint64_t r1 = A190490_isqrt(p1);
        uint64_t r2 = A190490_isqrt(p2);
        uint64_t v = r2 - 3 * r1;
        if (v == 2) {
            count++;
            if (count == n)
                return (seq_t)m;
        }
    }
}
