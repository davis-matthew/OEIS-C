/*
 * A034613  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 76.
 * https://oeis.org/A034613
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = t^19 - 456*t^15*d + 61560*t^11*d^2 - 2425920*t^7*d^3 +
 *            14507640*t^3*d^4, t = g.f. of A004011 (theta of D4), d = g.f. of
 *            A002288; truncated power series arithmetic
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 5, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A004011_a(idx_t n) {
    if (n == 0) return 1;
    seq_t n_seq = (seq_t)n;
    seq_t odd_part = n_seq;
    while (odd_part % 2 == 0) odd_part /= 2;
    seq_t sum = 0;
    for (seq_t i = 1; i * i <= odd_part; i += 2) {
        if (odd_part % i == 0) {
            sum += i;
            if (i != odd_part / i) sum += odd_part / i;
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

/* fills D[0..N-1] with A002288 */
static void A002288_fill(seq_t *D, idx_t N) {
    seq_t *Q = mem_new(seq_t, N);
    for (idx_t i = 0; i < N; i++) Q[i] = 0;
    Q[0] = 1;
    A002288_mul_cube(Q, N, 1);
    A002288_mul_pent(Q, N, 1);
    A002288_mul_cube(Q, N, 2);
    A002288_mul_pent(Q, N, 2);
    D[0] = 0;
    for (idx_t m = 1; m < N; m++) {
        idx_t M = m - 1;
        seq_t s = 0;
        idx_t i = 0, j = M;
        while (i < j) {
            s += Q[i] * Q[j];
            i++;
            j--;
        }
        s = s * 2;
        if (i == j) s += Q[i] * Q[i];
        D[m] = s;
    }
    mem_free(Q);
}

static seq_t *A034613_mul(const seq_t *A, const seq_t *B, idx_t N) {
    seq_t *C = mem_new(seq_t, N);
    for (idx_t i = 0; i < N; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += A[j] * B[i - j];
        C[i] = s;
    }
    return C;
}

static seq_t *A034613_res = NULL;
static idx_t A034613_len = 0;

static void A034613_build(idx_t N) {
    seq_t *T = mem_new(seq_t, N);
    seq_t *D = mem_new(seq_t, N);
    for (idx_t i = 0; i < N; i++) T[i] = A004011_a(i);
    A002288_fill(D, N);

    seq_t *t2 = A034613_mul(T, T, N);
    seq_t *t3 = A034613_mul(t2, T, N);
    seq_t *t4 = A034613_mul(t3, T, N);
    seq_t *t7 = A034613_mul(t4, t3, N);
    seq_t *t11 = A034613_mul(t7, t4, N);
    seq_t *t15 = A034613_mul(t11, t4, N);
    seq_t *t19 = A034613_mul(t15, t4, N);
    seq_t *d2 = A034613_mul(D, D, N);
    seq_t *d3 = A034613_mul(d2, D, N);
    seq_t *d4 = A034613_mul(d3, D, N);
    seq_t *p1 = A034613_mul(t15, D, N);
    seq_t *p2 = A034613_mul(t11, d2, N);
    seq_t *p3 = A034613_mul(t7, d3, N);
    seq_t *p4 = A034613_mul(t3, d4, N);

    seq_t *R = mem_new(seq_t, N);
    for (idx_t i = 0; i < N; i++) {
        R[i] = t19[i] - (seq_t)456 * p1[i] + (seq_t)61560 * p2[i]
             - (seq_t)2425920 * p3[i] + (seq_t)14507640 * p4[i];
    }

    mem_free(T); mem_free(D); mem_free(t2); mem_free(t3); mem_free(t4);
    mem_free(t7); mem_free(t11); mem_free(t15); mem_free(t19);
    mem_free(d2); mem_free(d3); mem_free(d4);
    mem_free(p1); mem_free(p2); mem_free(p3); mem_free(p4);

    if (A034613_res) mem_free(A034613_res);
    A034613_res = R;
    A034613_len = N;
}

seq_t a(idx_t n) {
    if (n >= A034613_len) {
        idx_t N = n + 1;
        if (N < 32) N = 32;
        if (N < 2 * A034613_len && n < 4096) N = 2 * A034613_len;
        A034613_build(N);
    }
    return A034613_res[n];
}
