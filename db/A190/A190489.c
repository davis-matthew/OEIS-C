/*
 * A190489  Positions of 1 in A190487.
 * https://oeis.org/A190489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index... i.e. a(n) = the n-th k >= 1 with
 *            floor(3*k*sqrt(2)) - 3*floor(k*sqrt(2)) = 1 (A190487(k) = 1);
 *            found by a linear scan
 * Range:     u8 n <= 85, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A190489_isqrt(__uint128_t x, idx_t hi)
{
    idx_t lo = 0;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if ((__uint128_t)mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

static int A190489_is_one(idx_t k)
{
    __uint128_t p1 = (__uint128_t)2 * k * k;
    __uint128_t p2 = (__uint128_t)18 * k * k;
    idx_t r1 = A190489_isqrt(p1, 2 * k + 1);
    idx_t r2 = A190489_isqrt(p2, 5 * k + 1);
    return (r2 - 3 * r1) == 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        k++;
        if (A190489_is_one(k))
            count++;
    }
    return (seq_t)k;
}
