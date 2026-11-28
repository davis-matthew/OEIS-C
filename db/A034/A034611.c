/*
 * A034611  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 68.
 * https://oeis.org/A034611
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. t^17 - 408*t^13*d + 45288*t^9*d^2 - 1171776*t^5*d^3 +
 *            1768680*t*d^4, t = g.f. of A004011, d = g.f. of A002288
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 5, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A004011_a(idx_t n) {
    if (n == 0) return 1;
    seq_t n_seq = (seq_t)n;
    seq_t op = n_seq;
    while (op % 2 == 0) op /= 2;
    seq_t sum = 0;
    for (seq_t i = 1; i * i <= op; i += 2) {
        if (op % i == 0) {
            sum += i;
            if (i != op / i) sum += op / i;
        }
    }
    return 24 * sum;
}

static void A002288_mul_cube(seq_t *T, idx_t L, idx_t s) {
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

static void A002288_mul_pent(seq_t *T, idx_t L, idx_t s) {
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

/* d series: d[0]=0, d[n] = sum Q(i)Q(n-1-i) */
static seq_t *A002288_series(idx_t L) {
    seq_t *Q = mem_new(seq_t, L);
    seq_t *D = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) Q[i] = 0;
    Q[0] = 1;
    A002288_mul_cube(Q, L, 1);
    A002288_mul_pent(Q, L, 1);
    A002288_mul_cube(Q, L, 2);
    A002288_mul_pent(Q, L, 2);
    for (idx_t n = 0; n < L; n++) {
        seq_t s = 0;
        if (n > 0) {
            for (idx_t i = 0; i < n; i++) s += Q[i] * Q[n - 1 - i];
        }
        D[n] = s;
    }
    mem_free(Q);
    return D;
}

static seq_t *pmul(const seq_t *A, const seq_t *B, idx_t L) {
    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += A[j] * B[i - j];
        R[i] = s;
    }
    return R;
}

static seq_t *A034611_R = NULL;
static idx_t A034611_len = 0;

static void A034611_build(idx_t need) {
    idx_t L = need;
    if (A034611_len > 0 && 2 * A034611_len > L) L = 2 * A034611_len;
    seq_t *T1 = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) T1[i] = A004011_a(i);
    seq_t *D1 = A002288_series(L);
    seq_t *T2 = pmul(T1, T1, L);
    seq_t *T4 = pmul(T2, T2, L);
    seq_t *T8 = pmul(T4, T4, L);
    seq_t *T16 = pmul(T8, T8, L);
    seq_t *T17 = pmul(T16, T1, L);
    seq_t *T12 = pmul(T8, T4, L);
    seq_t *T13 = pmul(T12, T1, L);
    seq_t *T9 = pmul(T8, T1, L);
    seq_t *T5 = pmul(T4, T1, L);
    seq_t *D2 = pmul(D1, D1, L);
    seq_t *D3 = pmul(D2, D1, L);
    seq_t *D4 = pmul(D2, D2, L);
    seq_t *X1 = pmul(T13, D1, L);
    seq_t *X2 = pmul(T9, D2, L);
    seq_t *X3 = pmul(T5, D3, L);
    seq_t *X4 = pmul(T1, D4, L);
    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        seq_t pos = T17[i] + (seq_t)45288 * X2[i] + (seq_t)1768680 * X4[i];
        seq_t neg = (seq_t)408 * X1[i] + (seq_t)1171776 * X3[i];
        R[i] = pos - neg;
    }
    mem_free(T1); mem_free(D1); mem_free(T2); mem_free(T4); mem_free(T8);
    mem_free(T16); mem_free(T17); mem_free(T12); mem_free(T13); mem_free(T9);
    mem_free(T5); mem_free(D2); mem_free(D3); mem_free(D4);
    mem_free(X1); mem_free(X2); mem_free(X3); mem_free(X4);
    if (A034611_R) mem_free(A034611_R);
    A034611_R = R;
    A034611_len = L;
}

seq_t a(idx_t n) {
    if (n + 1 > A034611_len) A034611_build(n + 1);
    return A034611_R[n];
}
