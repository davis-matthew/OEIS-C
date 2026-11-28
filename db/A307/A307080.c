/*
 * A307080  a(n) = exp(1) * Sum_{k>=0} (-1)^k*(n*k + 1)^n/k!.
 * https://oeis.org/A307080
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k) * n^k * A000587(k)
 * Range:     i8 n <= 3, i16 n <= 5, i32 n <= 8, i64 n <= 12, i128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

/* A000587 terms 0..n via Aitken array: T(0,0)=1, T(m+1,0)=-T(m,m), T(m+1,k+1)=T(m+1,k)+T(m,k) */
static void A000587_fill(seq_t *terms, seq_t *row, idx_t n) {
    idx_t m, k;
    terms[0] = 1;
    row[0] = 1;
    for (m = 0; m < n; m++) {
        seq_t carry = 0, old;
        carry -= row[m];
        for (k = 0; k <= m; k++) {
            old = row[k];
            row[k] = carry;
            carry += old;
        }
        row[m + 1] = carry;
        terms[m + 1] = row[0];
    }
}

seq_t a(idx_t n) {
    seq_t *terms = mem_new(seq_t, (size_t)n + 2);
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    seq_t sum = 0, binom = 1, pw = 1;
    idx_t k;
    A000587_fill(terms, row, n);
    for (k = 0; k <= n; k++) {
        sum += binom * pw * terms[k];
        binom = binom * ((seq_t)n - (seq_t)k) / ((seq_t)k + 1);
        pw = pw * (seq_t)n;
    }
    mem_free(terms);
    mem_free(row);
    return sum;
}
