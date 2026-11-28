/*
 * A354239  Expansion of e.g.f. (2 - exp(x))^(x/2).
 * https://oeis.org/A354239
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 1; a(n) = (-1/2) * Sum_{k=1..n} A052862(k) *
 *            binomial(n-1,k-1) * a(n-k), with A052862(k) = 2*k*A000670(k-2)
 *            for k >= 3, A052862(0)=A052862(1)=0, A052862(2)=2
 * Range:     i8 n <= 5, i16 n <= 8, i32 n <= 12, i64 n <= 19, i128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static void adv_row(seq_t *row, idx_t m)
{
    /* row holds C(m,0..m); turn it into C(m+1,0..m+1) */
    row[m + 1] = (seq_t)1;
    for (idx_t j = m; j >= 1; --j)
        row[j] = row[j] + row[j - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 3);
    seq_t *F = mem_new(seq_t, N + 3);
    seq_t *A = mem_new(seq_t, N + 3);
    seq_t *r = mem_new(seq_t, N + 3);

    /* ordered Bell numbers F[0..n] */
    row[0] = (seq_t)1;               /* C(0,.) */
    F[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        adv_row(row, i - 1);         /* now C(i,.) */
        seq_t s = (seq_t)0;
        for (idx_t k = 1; k <= i; ++k)
            s = s + row[k] * F[i - k];
        F[i] = s;
    }

    /* A052862 */
    for (idx_t k = 0; k <= n; ++k) {
        if (k < 2) A[k] = (seq_t)0;
        else if (k == 2) A[k] = (seq_t)2;
        else A[k] = (seq_t)2 * (seq_t)k * F[k - 2];
    }

    /* main recurrence, values in F reused as storage for a */
    seq_t *v = F;
    v[0] = (seq_t)1;
    r[0] = (seq_t)1;                 /* C(0,.) */
    for (idx_t m = 1; m <= n; ++m) {
        if (m > 1) adv_row(r, m - 2);  /* now C(m-1,.) */
        seq_t s = (seq_t)0;
        for (idx_t k = 1; k <= m; ++k)
            s = s + A[k] * r[k - 1] * v[m - k];
        v[m] = -(s / (seq_t)2);
    }
    seq_t res = v[n];
    mem_free(row);
    mem_free(F);
    mem_free(A);
    mem_free(r);
    return res;
}
