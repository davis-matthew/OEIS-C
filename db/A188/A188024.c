/*
 * A188024  Positions of 0 in A188020; complement of A188025.
 * https://oeis.org/A188024
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188020(m) = 0, where A188020(m) = [m*r]
 *            - [(m-7)*r] - [7*r], r = (1+sqrt(5))/2 (search over m, computing
 *            [m*r] exactly via integer square roots)
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A188024_u128;

/* floor(sqrt(x)) for x < 2^126 */
static uint64_t A188024_isqrt(A188024_u128 x)
{
    uint64_t lo = 0, hi = 1;
    while ((A188024_u128)hi * hi <= x)
        hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi */
    while (hi - lo > 1)
    {
        uint64_t mid = lo + (hi - lo) / 2;
        if ((A188024_u128)mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

/* floor(m*phi) for m >= 0 */
static uint64_t A188024_fphi(uint64_t m)
{
    A188024_u128 t = (A188024_u128)m * m * 5;
    uint64_t s = A188024_isqrt(t);
    return (uint64_t)(((A188024_u128)m + s) / 2);
}

static int A188024_is_zero(uint64_t m)
{
    int64_t v;
    if (m >= 7)
        v = (int64_t)A188024_fphi(m) - (int64_t)A188024_fphi(m - 7) - 11;
    else
        v = (int64_t)A188024_fphi(m) + (int64_t)A188024_fphi(7 - m) - 10;
    return v == 0;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n)
    {
        m++;
        if (A188024_is_zero(m))
            count++;
    }
    return (seq_t)m;
}
