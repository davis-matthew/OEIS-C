/*
 * A361494  Expansion of e.g.f. 1/(1 - log(2 - exp(x))).
 * https://oeis.org/A361494
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} (-1)^k * Stirling2(n,k) * A006252(k), where
 *            A006252(m) = Sum_{k=1..m} (-1)^(k-1) * (k-1)! * binomial(m,k) *
 *            A006252(m-k), A006252(0) = 1
 * Range:     i8 n <= 6, i16 n <= 8, i32 n <= 12, i64 n <= 20, i128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A361494_a(idx_t n) {
    idx_t i, k;
    seq_t *A = mem_new(seq_t, (size_t)n + 2);
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    seq_t *st = mem_new(seq_t, (size_t)n + 2);
    seq_t res = 0;
    A[0] = 1;
    row[0] = 1;
    for (i = 1; i <= n; i++) {
        seq_t s = 0, f = 1;
        row[i] = 1;
        for (k = i - 1; k >= 1; k--) row[k] += row[k - 1];
        for (k = 1; k <= i; k++) {
            seq_t t = f * row[k];
            t = t * A[i - k];
            if (k & 1) s += t; else s -= t;
            f *= (seq_t)k;
        }
        A[i] = s;
    }
    st[0] = 1;
    for (i = 1; i <= n; i++) {
        for (k = i; k >= 1; k--) st[k] = (seq_t)k * st[k] + st[k - 1];
        st[0] = 0;
    }
    for (k = 0; k <= n; k++) {
        seq_t t = st[k] * A[k];
        if (k & 1) res -= t; else res += t;
    }
    mem_free(A);
    mem_free(row);
    mem_free(st);
    return res;
}

seq_t a(idx_t n) {
    return A361494_a(n);
}
