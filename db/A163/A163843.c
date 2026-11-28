/*
 * A163843  Row sums of triangle A163840.
 * https://oeis.org/A163843
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} binomial(n+1,i)*A056040(i) (the double sum
 *            collapses by the hockey-stick identity)
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 19, u64 n <= 39, u128 n <= 79,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n)
{
    seq_t c = 1;   /* binomial(n+1, i) */
    seq_t s = 1;   /* swinging factorial of i */
    seq_t sum = 0;
    for (idx_t i = 0; i <= n; ++i) {
        if (i > 0) {
            if (i & 1U) s = s * (seq_t)i;
            else s = s * 2 / (seq_t)(i / 2);
            c = c * ((seq_t)n + 1 - (seq_t)(i - 1)) / (seq_t)i;
        }
        sum += c * s;
    }
    return sum;
}
