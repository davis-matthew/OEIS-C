/*
 * A194166  Partial sums of A194165.
 * https://oeis.org/A194166
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A194165(j), where A194165(j) =
 *            floor(phi*j(j+1)/2) - Sum_{k=1..j} floor(k*phi),
 *            phi=(1+sqrt(5))/2
 * Range:     u8 n <= 3, u16 n <= 14, u32 n <= 241, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194166_isqrt(seq_t x)
{
    if (x == 0) return 0;
    seq_t lo = 1, hi = 1;
    while (hi <= x / hi)
        hi <<= 1;
    /* find smallest value whose square exceeds x, in (lo, hi] */
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid <= x / mid)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A194166_floor_phi(seq_t k)
{
    return (k + A194166_isqrt((seq_t)5 * k * k)) / 2;
}

seq_t a(idx_t n)
{
    seq_t res = 0;
    seq_t F = 0;
    seq_t T = 0;
    for (idx_t j = 1; j <= n; ++j)
    {
        seq_t js = (seq_t)j;
        T += js;
        F += A194166_floor_phi(js);
        res += A194166_floor_phi(T) - F;
    }
    return res;
}
