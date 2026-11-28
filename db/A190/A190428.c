/*
 * A190428  Positions of 0 in A190427.
 * https://oeis.org/A190428
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190427(m) = 0, where A190427(m) =
 *            floor((2m+1)*phi) - 2*floor(m*phi) - 1; found by a linear scan
 *            over m
 * Range:     u8 none, u16 n <= 10, u32 n <= 2798, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 3482
 * Validated: full, timeout, 3482 terms through n = 3482 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* floor(sqrt(x)) by binary search, upper bound hi */
static seq_t A190428_isqrt(seq_t x, seq_t hi)
{
    seq_t lo = 0;
    while (lo < hi)
    {
        seq_t mid = (lo + hi + 1) / 2;
        if (mid <= x / mid)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

/* floor(k*phi) */
static seq_t A190428_floor_phi(seq_t k)
{
    seq_t sq = k * k * (seq_t)5;
    seq_t s = A190428_isqrt(sq, k * (seq_t)3 + 1);
    return (k + s) / 2;
}

/* A190427(m) */
static seq_t A190428_A190427_a(seq_t m)
{
    seq_t fn = A190428_floor_phi(m);
    seq_t f2 = A190428_floor_phi(m * (seq_t)2 + 1);
    return f2 - fn * (seq_t)2 - 1;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    seq_t m = 0;
    while (cnt < n)
    {
        m++;
        if (A190428_A190427_a(m) == 0)
            cnt++;
    }
    return m;
}
