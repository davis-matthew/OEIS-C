/*
 * A194252  Partial sums of A194251.
 * https://oeis.org/A194252
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} b(m), where b(m) = Sum_{k=1..m}
 *            floor(k*sqrt(8)) + m - 1 - floor(sqrt(8)*T(m)), T(m) = m(m+1)/2
 *            (b = A194251)
 * Range:     u8 n <= 2, u16 n <= 12, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194252_isqrt(seq_t x)
{
    if (x == 0) return (seq_t)0;
    seq_t hi = 1;
    while (hi <= x / hi) hi <<= 1;
    seq_t lo = hi >> 1;           /* lo*lo <= x < hi*hi */
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) lo = mid;
        else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t S = 0;      /* sum floor(k*sqrt8) */
    seq_t total = 0;
    seq_t N = (seq_t)n;
    for (seq_t m = 1; m <= N; ++m)
    {
        S += A194252_isqrt((seq_t)8 * m * m);
        seq_t T = m * (m + 1) / 2;
        seq_t fs = A194252_isqrt((seq_t)8 * T * T);
        total += (S + m - 1) - fs;
    }
    return total;
}
