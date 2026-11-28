/*
 * A038560  Binomial recurrence coefficients.
 * https://oeis.org/A038560
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = Sum_{j=0..n-1} binomial(n-1,j)*a(j) for n >= 2, a(0) = 2,
 *            a(1) = 3 (A032347 + A038559 both satisfy this recurrence, so
 *            their sum does too)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 11 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)2;
    if (n == 1) return (seq_t)3;

    size_t N = (size_t)n;
    seq_t *val = mem_new(seq_t, N + 1);
    val[0] = (seq_t)2;
    val[1] = (seq_t)3;

    for (size_t i = 2; i <= N; ++i) {
        seq_t m = (seq_t)(i - 1);
        seq_t binom = (seq_t)1;
        seq_t sum = val[0];
        for (size_t j = 1; j < i; ++j) {
            binom = binom * (m - (seq_t)(j - 1));
            binom = binom / (seq_t)j;
            sum += binom * val[j];
        }
        val[i] = sum;
    }

    seq_t result = val[N];
    mem_free(val);
    return result;
}
