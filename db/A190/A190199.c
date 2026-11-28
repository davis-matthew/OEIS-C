/*
 * A190199  Positions of 0 in A190198; complement of A190200.
 * https://oeis.org/A190199
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A190198(k)=0, where A190198(k) =
 *            floor(k*sqrt(3)+k/sqrt(3)) - floor(k*sqrt(3)) -
 *            floor(k/sqrt(3)); found by linear search with exact integer
 *            square roots
 * Range:     u8 n <= 128, u16 n <= 5500, u32 n <= 5500, u64 n <= 5500,
 *            u128 n <= 5500, big any n
 * Validated: full, pass, 5500 terms through n = 5500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A190199_u128;

static uint64_t A190199_isqrt(A190199_u128 x)
{
    uint64_t lo = 0, hi = ((uint64_t)1 << 63);
    while (lo < hi)
    {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((A190199_u128)mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

static int A190199_is_zero(uint64_t k)
{
    A190199_u128 kk = (A190199_u128)k * k;
    uint64_t s = A190199_isqrt(kk * 3);
    uint64_t r = s / 3;
    uint64_t t = A190199_isqrt(kk * 48) / 3;
    return t == s + r;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, k = 0;
    while (cnt < (uint64_t)n)
    {
        k++;
        if (A190199_is_zero(k))
            cnt++;
    }
    return (seq_t)k;
}
