/*
 * A190884  Positions of 2 in A189480.
 * https://oeis.org/A190884
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A189480(k) = 2, where A189480(k) =
 *            floor(4*k*sqrt(5)) - 4*floor(k*sqrt(5)); found by a linear scan
 *            over k
 * Range:     u8 none, u16 n <= 7, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190884_isqrt(seq_t x)
{
    seq_t lo, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    lo = hi >> 1;
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

static seq_t A190884_val(seq_t k)
{
    seq_t k2 = k * k;
    seq_t f1 = A190884_isqrt((seq_t)5 * k2);
    seq_t f4 = A190884_isqrt((seq_t)80 * k2);
    return f4 - (seq_t)4 * f1;
}

seq_t a(idx_t n)
{
    seq_t k = 0;
    idx_t cnt = 0;
    while (cnt < n)
    {
        k++;
        if (A190884_val(k) == 2)
            cnt++;
    }
    return k;
}
