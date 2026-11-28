/*
 * A397285  Row sums of A397284.
 * https://oeis.org/A397285
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n} binomial(n,j) * 2^(n-j) * (2j+1)^(j-1),
 *            where the j=0 term is 2^n (row sums of A397284)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 14, u128 n <= 23,
 *            big any n
 * Validated: full, pass, 351 terms through n = 350 (2026-11-26)
 * Helpers:   binomial, ipow, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/binomial.h"
#include "../utils/ipow.h"
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    seq_t sum = pow2(n); /* j = 0 term */
    for (idx_t j = 1; j <= n; ++j) {
        seq_t term = binomial(n, j);
        term = term * pow2(n - j);
        term = term * ipow((seq_t)(2 * j + 1), (seq_t)(j - 1));
        sum += term;
    }
    return sum;
}
