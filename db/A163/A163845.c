/*
 * A163845  Row sums of triangle A163842.
 * https://oeis.org/A163845
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} binomial(n+1,i)*(2i+1)$, where (2i+1)$ =
 *            (2i+1)*binomial(2i,i) (swinging factorial A056040); equals
 *            Sum_{k=0..n} Sum_{i=k..n} binomial(n-k,n-i)*(2i+1)$
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 11, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t total = 0;
    seq_t b = 1;   /* binomial(n+1, i) */
    seq_t c = 1;   /* binomial(2i, i) */
    for (idx_t i = 0; i <= n; ++i) {
        if (i > 0) {
            c = c * (seq_t)2 * ((seq_t)(2 * i) - 1) / (seq_t)i;
            b = b * ((seq_t)n + 1 - (seq_t)(i - 1)) / (seq_t)i;
        }
        total += b * (c * ((seq_t)(2 * i) + 1));
    }
    return total;
}
