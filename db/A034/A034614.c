/*
 * A034614  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 80.
 * https://oeis.org/A034614
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t^20 - 480*t^16*d + 70560*t^12*d^2 -
 *            3279360*t^8*d^3 + 29746080*t^4*d^4 - 12773376*d^5 ), t = sum
 *            A004011(k) x^k, d = sum A002288(k) x^k (power series truncated
 *            at x^n)
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 5, u64 n <= 10, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A034614_t4011(idx_t n) {
    if (n == 0) return 1;
    seq_t o = (seq_t)n;
    while (o % 2 == 0) o /= 2;
    seq_t sum = 0;
    for (seq_t i = 1; i * i <= o; i += 2) {
        if (o % i == 0) {
            sum += i;
            if (i != o / i) sum += o / i;
        }
    }
    return 24 * sum;
}

static void A034614_cube(seq_t *T, idx_t L, idx_t s) {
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

static void A034614_pent(seq_t *T, idx_t L, idx_t s) {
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

static seq_t *A034614_mul(const seq_t *A, const seq_t *B, idx_t L) {
    seq_t *C = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += A[j] * B[i - j];
        C[i] = s;
    }
    return C;
}

static seq_t *A034614_res = NULL;
static idx_t A034614_len = 0;

static void A034614_build(idx_t L) {
    seq_t *t = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) t[i] = A034614_t4011(i);

    seq_t *Q = mem_new(seq_t, L);
    Q[0] = 1;
    A034614_cube(Q, L, 1);
    A034614_pent(Q, L, 1);
    A034614_cube(Q, L, 2);
    A034614_pent(Q, L, 2);
    seq_t *Q2 = A034614_mul(Q, Q, L);
    seq_t *d = mem_new(seq_t, L);
    for (idx_t i = 1; i < L; i++) d[i] = Q2[i - 1];
    mem_free(Q);
    mem_free(Q2);

    seq_t *t2 = A034614_mul(t, t, L);
    seq_t *t4 = A034614_mul(t2, t2, L);
    seq_t *t8 = A034614_mul(t4, t4, L);
    seq_t *t12 = A034614_mul(t8, t4, L);
    seq_t *t16 = A034614_mul(t8, t8, L);
    seq_t *t20 = A034614_mul(t16, t4, L);
    seq_t *d2 = A034614_mul(d, d, L);
    seq_t *d3 = A034614_mul(d2, d, L);
    seq_t *d4 = A034614_mul(d2, d2, L);
    seq_t *d5 = A034614_mul(d4, d, L);
    seq_t *p1 = A034614_mul(t16, d, L);
    seq_t *p2 = A034614_mul(t12, d2, L);
    seq_t *p3 = A034614_mul(t8, d3, L);
    seq_t *p4 = A034614_mul(t4, d4, L);

    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        seq_t pos = t20[i] + (seq_t)70560 * p2[i] + (seq_t)29746080 * p4[i];
        seq_t neg = (seq_t)480 * p1[i] + (seq_t)3279360 * p3[i] + (seq_t)12773376 * d5[i];
        R[i] = pos - neg;
    }

    mem_free(t); mem_free(d); mem_free(t2); mem_free(t4); mem_free(t8);
    mem_free(t12); mem_free(t16); mem_free(t20); mem_free(d2); mem_free(d3);
    mem_free(d4); mem_free(d5); mem_free(p1); mem_free(p2); mem_free(p3); mem_free(p4);

    if (A034614_res) mem_free(A034614_res);
    A034614_res = R;
    A034614_len = L;
}

seq_t a(idx_t n) {
    if (n + 1 > A034614_len) {
        idx_t L = n + 1;
        if (L < 32) L = 32;
        A034614_build(L);
    }
    return A034614_res[n];
}
