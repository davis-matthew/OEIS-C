/*
 * A362849  Triangle read by rows, T(n, k) = A243664(n) * binomial(n, k).
 * https://oeis.org/A362849
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A243664(n)*binomial(n,k), flattened by rows; A243664(n)
 *            = Sum_{k=1..n} binomial(3*n,3*k)*A243664(n-k), A243664(0) = 1
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 20, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A243664_a(idx_t n)
{
    seq_t *c = mem_new(seq_t, (size_t)n + 1);
    c[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t sum = 0;
        seq_t bin = 1;
        for (idx_t k = 1; k <= i; ++k) {
            seq_t m1 = (seq_t)(3 * i - 3 * (k - 1));
            seq_t num = m1 * (m1 - 1) * (m1 - 2);
            seq_t d1 = (seq_t)(3 * k);
            seq_t den = d1 * (d1 - 1) * (d1 - 2);
            bin = bin * num;
            bin = bin / den;
            sum += bin * c[i - k];
        }
        c[i] = sum;
    }
    seq_t r = c[n];
    mem_free(c);
    return r;
}

static seq_t tri_binom(idx_t n, idx_t k)
{
    if (k > n - k) k = n - k;
    seq_t r = 1;
    for (idx_t j = 0; j < k; ++j) {
        r = r * (seq_t)(n - j);
        r = r / (seq_t)(j + 1);
    }
    return r;
}

seq_t a(idx_t m)
{
    idx_t row = 0;
    idx_t rem = m;
    while (rem > row) {
        rem -= row + 1;
        ++row;
    }
    return A243664_a(row) * tri_binom(row, rem);
}
