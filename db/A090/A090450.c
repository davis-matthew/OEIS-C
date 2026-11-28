/*
 * A090450  Row sums of triangle A090447.
 * https://oeis.org/A090450
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{m=0..n} Product_{k=0..m} binomial(n,k)
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 7, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t c = 1;    /* binomial(n, k) */
    seq_t p = 1;    /* running product of binomials */
    seq_t sum = 0;
    for (idx_t k = 0; k <= n; ++k) {
        if (k > 0) {
            c = c * ((seq_t)n - (seq_t)k + 1) / (seq_t)k;
        }
        p = p * c;
        sum += p;
    }
    return sum;
}
