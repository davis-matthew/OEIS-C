/*
 * A184751  a(n) = A184750(n)/A133151(n) unless A133151(n) = 0 in which case
 *          a(n) = 0.
 * https://oeis.org/A184751
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = X/k, where X = A184750(n) = (3n^2-7n-2)/2 and k =
 *            A133151(n) is the smallest divisor of X greater than 3n+1; a(n)
 *            = 0 for n <= 4 or when no such k exists. Computed by trial
 *            division
 * Range:     u8 n <= 14, u16 n <= 210, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 4)
        return (seq_t)0;

    seq_t sn = (seq_t)n;
    seq_t delta = (seq_t)3 * sn + (seq_t)1;
    seq_t X = ((seq_t)3 * sn * sn - (seq_t)7 * sn - (seq_t)2) / (seq_t)2;

    if (X <= delta)
        return (seq_t)0;

    seq_t best = X; /* smallest divisor of X exceeding delta */
    for (seq_t i = (seq_t)2; i * i <= X; ++i)
    {
        if (X % i == (seq_t)0)
        {
            seq_t d2 = X / i;
            if (i > delta && i < best)
                best = i;
            if (d2 > delta && d2 < best)
                best = d2;
        }
    }

    return X / best;
}
