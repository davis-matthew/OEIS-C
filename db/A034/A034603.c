/*
 * A034603  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 36.
 * https://oeis.org/A034603
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. A(x) = t(x)^9 - 216*t(x)^5*d(x) + 3240*t(x)*d(x)^2, t =
 *            A004011 g.f., d = A002288 g.f
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 5, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* multiply T (length L) in place by E(q^s)^3 */
static void A034603_mul_cube(seq_t *T, idx_t L, idx_t s) {
    for (idx_t i = L; i-- > 0;) {
        seq_t acc = T[i];
        for (idx_t k = 1;; k++) {
            idx_t e = s * (k * (k + 1) / 2);
            if (e > i) break;
            if (k & 1) acc -= T[i - e] * (seq_t)(2 * k + 1);
            else       acc += T[i - e] * (seq_t)(2 * k + 1);
        }
        T[i] = acc;
    }
}

/* multiply T (length L) in place by E(q^s) */
static void A034603_mul_pent(seq_t *T, idx_t L, idx_t s) {
    for (idx_t i = L; i-- > 0;) {
        seq_t acc = T[i];
        for (idx_t k = 1;; k++) {
            idx_t e1 = s * (k * (3 * k - 1) / 2);
            if (e1 > i) break;
            idx_t e2 = s * (k * (3 * k + 1) / 2);
            if (k & 1) {
                acc -= T[i - e1];
                if (e2 <= i) acc -= T[i - e2];
            } else {
                acc += T[i - e1];
                if (e2 <= i) acc += T[i - e2];
            }
        }
        T[i] = acc;
    }
}

/* truncated product of A and B, length L */
static seq_t *A034603_pmul(const seq_t *A, const seq_t *B, idx_t L) {
    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += A[j] * B[i - j];
        R[i] = s;
    }
    return R;
}

static seq_t *A034603_res = NULL;
static idx_t A034603_len = 0;

static void A034603_build(idx_t need) {
    idx_t L = need;
    if (A034603_len > 0 && 2 * A034603_len > L) L = 2 * A034603_len;
    if (L < 8) L = 8;

    /* t = A004011 */
    seq_t *t = mem_new(seq_t, L);
    for (idx_t d = 1; d < L; d += 2)
        for (idx_t m = d; m < L; m += d) t[m] += (seq_t)d;
    for (idx_t m = 1; m < L; m++) t[m] = t[m] * 24;
    t[0] = 1;

    /* Q = prod (1-q^m)^4 (1-q^2m)^4 */
    seq_t *Q = mem_new(seq_t, L);
    Q[0] = 1;
    A034603_mul_cube(Q, L, 1);
    A034603_mul_pent(Q, L, 1);
    A034603_mul_cube(Q, L, 2);
    A034603_mul_pent(Q, L, 2);
    seq_t *Q2 = A034603_pmul(Q, Q, L);
    seq_t *d = mem_new(seq_t, L);
    for (idx_t i = 1; i < L; i++) d[i] = Q2[i - 1];
    mem_free(Q);
    mem_free(Q2);

    seq_t *t2 = A034603_pmul(t, t, L);
    seq_t *t4 = A034603_pmul(t2, t2, L);
    seq_t *t5 = A034603_pmul(t4, t, L);
    seq_t *t8 = A034603_pmul(t4, t4, L);
    seq_t *t9 = A034603_pmul(t8, t, L);
    seq_t *d2 = A034603_pmul(d, d, L);
    seq_t *X = A034603_pmul(t5, d, L);
    seq_t *Y = A034603_pmul(t, d2, L);

    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++)
        R[i] = t9[i] - X[i] * 216 + Y[i] * 3240;

    mem_free(t); mem_free(d); mem_free(t2); mem_free(t4); mem_free(t5);
    mem_free(t8); mem_free(t9); mem_free(d2); mem_free(X); mem_free(Y);
    if (A034603_res) mem_free(A034603_res);
    A034603_res = R;
    A034603_len = L;
}

seq_t a(idx_t n) {
    if (n + 1 > A034603_len) A034603_build(n + 1);
    return A034603_res[n];
}
