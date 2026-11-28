/*
 * A341727  Column 1 of A341724.
 * https://oeis.org/A341727
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (-1)^(n-1)*n*A000557(n-1), where A000557(m) =
 *            Sum_{k=0..m} Sum_{j=0..k} (-1)^j*binomial(k,j)*(k-2*j)^m
 * Range:     i8 n <= 3, i16 n <= 6, i32 n <= 9, i64 n <= 16, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   binomial, ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/binomial.h"
#include "../utils/ipow_idx.h"

static seq_t A000557_a(idx_t n) {
    seq_t result = 0;

    for (idx_t k = 0; k <= n; k++) {
        for (idx_t j = 0; j <= k; j++) {
            seq_t binom = binomial(k, j);
            seq_t base = (seq_t)k - 2 * (seq_t)j;
            seq_t power = ipow_idx(base, n);
            seq_t term = binom * power;

            if (j % 2 == 0) {
                result += term;
            } else {
                result -= term;
            }
        }
    }

    return result;
}

seq_t a(idx_t n) {
    seq_t v = (seq_t)n * A000557_a(n - 1);
    if ((n - 1) % 2 == 1) {
        v = -v;
    }
    return v;
}
