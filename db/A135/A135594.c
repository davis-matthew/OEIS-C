/*
 * A135594  a(n) = (1/2^n) * Sum_{i=0..n} (-1)^(n-i) * binomial(n,i) *
 *          A000364(i).
 * https://oeis.org/A135594
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (1/2^n) * Sum_{i=0..n} (-1)^(n-i) * binomial(n,i) *
 *            A000364(i); computed as the series coefficient [x^n] of 1/Q(0),
 *            where Q(k) = 1 + x - x*c_k/(1 - x*c_k/Q(k+1)), c_k = (2k+1)(k+1)
 *            (OEIS continued fraction), truncated
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 8, u64 n <= 13, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

/* SHARED_HELPER: inverse of a power series with constant term 1 (truncated to L terms) */
static void a135594_invert(const seq_t *q, seq_t *p, idx_t L) {
    p[0] = 1;
    for (idx_t m = 1; m < L; m++) {
        seq_t s = 0;
        for (idx_t j = 1; j <= m; j++)
            s += q[j] * p[m - j];
        p[m] = (seq_t)0 - s;
    }
}

static seq_t *a135594_vals = NULL;
static idx_t a135594_have = 0;

seq_t a(idx_t n) {
    if (n < a135594_have)
        return a135594_vals[n];

    idx_t N = n;
    if (N < 16) N = 16;
    idx_t L = N + 1;
    idx_t K = N / 2 + 2;

    seq_t *Q = mem_new(seq_t, (size_t)(L + 1));
    seq_t *P = mem_new(seq_t, (size_t)(L + 1));
    seq_t *D = mem_new(seq_t, (size_t)(L + 1));
    seq_t *I = mem_new(seq_t, (size_t)(L + 1));

    Q[0] = 1;
    Q[1] = 1;
    for (idx_t k = K + 1; k-- > 0; ) {
        seq_t c = ((seq_t)(2 * k + 1)) * ((seq_t)k + 1);
        a135594_invert(Q, P, L);
        D[0] = 1;
        for (idx_t m = 1; m < L; m++)
            D[m] = (seq_t)0 - c * P[m - 1];
        a135594_invert(D, I, L);
        Q[0] = 1;
        for (idx_t m = 1; m < L; m++) {
            seq_t v = (seq_t)0 - c * I[m - 1];
            if (m == 1) v += 1;
            Q[m] = v;
        }
    }
    a135594_invert(Q, P, L);

    mem_free(Q);
    mem_free(D);
    mem_free(I);
    if (a135594_vals != NULL) mem_free(a135594_vals);
    a135594_vals = P;
    a135594_have = L;
    return a135594_vals[n];
}
