/*
 * A034609  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 60.
 * https://oeis.org/A034609
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: t(x)^15 - 360*t(x)^11*d(x) + 31320*t(x)^7*d(x)^2 -
 *            429120*t(x)^3*d(x)^3, t = A004011 (a(0)=1, a(n)=24*sigma(odd
 *            part of n)), d = A002288 (x*Product (1-x^m)^8*(1-x^2m)^8)
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 5, u64 n <= 11, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static void A034609_cube(seq_t *T, idx_t L, idx_t s) {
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

static void A034609_pent(seq_t *T, idx_t L, idx_t s) {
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

static seq_t *A034609_mul(const seq_t *A, const seq_t *B, idx_t L) {
    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += A[j] * B[i - j];
        R[i] = s;
    }
    return R;
}

static seq_t *A034609_res = NULL;
static idx_t A034609_len = 0;

static void A034609_build(idx_t L) {
    seq_t *t = mem_new(seq_t, L);
    t[0] = 1;
    for (idx_t n = 1; n < L; n++) {
        idx_t o = n;
        while (o % 2 == 0) o /= 2;
        seq_t sum = 0;
        for (idx_t i = 1; i * i <= o; i += 2) {
            if (o % i == 0) {
                sum += (seq_t)i;
                if (i != o / i) sum += (seq_t)(o / i);
            }
        }
        t[n] = sum * 24;
    }
    seq_t *Q = mem_new(seq_t, L);
    Q[0] = 1;
    A034609_cube(Q, L, 1);
    A034609_pent(Q, L, 1);
    A034609_cube(Q, L, 2);
    A034609_pent(Q, L, 2);
    seq_t *QQ = A034609_mul(Q, Q, L);
    seq_t *d = mem_new(seq_t, L);
    for (idx_t i = 1; i < L; i++) d[i] = QQ[i - 1];
    mem_free(Q);
    mem_free(QQ);

    seq_t *t2 = A034609_mul(t, t, L);
    seq_t *t3 = A034609_mul(t2, t, L);
    seq_t *t4 = A034609_mul(t2, t2, L);
    seq_t *t7 = A034609_mul(t4, t3, L);
    seq_t *t8 = A034609_mul(t4, t4, L);
    seq_t *t11 = A034609_mul(t8, t3, L);
    seq_t *t15 = A034609_mul(t11, t4, L);
    seq_t *d2 = A034609_mul(d, d, L);
    seq_t *d3 = A034609_mul(d2, d, L);
    seq_t *p1 = A034609_mul(t11, d, L);
    seq_t *p2 = A034609_mul(t7, d2, L);
    seq_t *p3 = A034609_mul(t3, d3, L);

    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        R[i] = t15[i] - p1[i] * 360 + p2[i] * 31320 - p3[i] * 429120;
    }
    mem_free(t); mem_free(d); mem_free(t2); mem_free(t3); mem_free(t4);
    mem_free(t7); mem_free(t8); mem_free(t11); mem_free(t15);
    mem_free(d2); mem_free(d3); mem_free(p1); mem_free(p2); mem_free(p3);
    if (A034609_res) mem_free(A034609_res);
    A034609_res = R;
    A034609_len = L;
}

seq_t a(idx_t n) {
    if (n >= A034609_len) {
        idx_t L = n + 1;
        if (L < 2 * A034609_len) L = 2 * A034609_len;
        if (L < 16) L = 16;
        A034609_build(L);
    }
    return A034609_res[n];
}
