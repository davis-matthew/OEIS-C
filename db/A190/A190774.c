/*
 * A190774  Positions of 3 in A190770.
 * https://oeis.org/A190774
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 3 in A190770, where A190770(m) =
 *            floor((3m+1)/sqrt(2)) - 3*floor(m/sqrt(2)); found by scanning m
 *            = 1, 2, 3,
 * Range:     u8 none, u16 n <= 14, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190774_isqrt(seq_t v)
{
    if (v < 2) return v;
    seq_t lo = 1, hi = v / 2 + 1; /* sqrt(v) <= v/2+1 for v >= 2 */
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= v / mid)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

/* floor(x / sqrt(2)) = floor(floor(sqrt(2 x^2)) / 2) */
static seq_t A190774_fdiv(seq_t x)
{
    seq_t s = A190774_isqrt((seq_t)2 * x * x);
    return s / 2;
}

static int A190774_is3(seq_t m)
{
    seq_t v = A190774_fdiv((seq_t)3 * m + 1) - (seq_t)3 * A190774_fdiv(m);
    return v == 3;
}

seq_t a(idx_t n)
{
    seq_t m = 0;
    idx_t cnt = 0;
    while (cnt < n)
    {
        m++;
        if (A190774_is3(m))
            cnt++;
    }
    return m;
}
