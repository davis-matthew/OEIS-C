/*
 * A034608  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 56.
 * https://oeis.org/A034608
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = t(x)^14 - 336*t(x)^10*d(x) + 25200*t(x)^6*d(x)^2 -
 *            215040*t(x)^2*d(x)^3, t = A004011 g.f., d = A002288 g.f
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 5, u64 n <= 12, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static void A034608_cube(seq_t *T, idx_t L, idx_t s) {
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

static void A034608_pent(seq_t *T, idx_t L, idx_t s) {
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

/* C = A*B truncated to length L */
static seq_t *A034608_mul(const seq_t *A, const seq_t *B, idx_t L) {
    seq_t *C = mem_new(seq_t, L);
    for (idx_t m = 0; m < L; m++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= m; i++) s += A[i] * B[m - i];
        C[m] = s;
    }
    return C;
}

static seq_t *A034608_R = NULL;
static idx_t A034608_rlen = 0;

static void A034608_build(idx_t L) {
    seq_t *t = mem_new(seq_t, L);
    t[0] = 1;
    for (idx_t m = 1; m < L; m++) {
        idx_t o = m;
        while (o % 2 == 0) o /= 2;
        seq_t sum = 0;
        for (idx_t i = 1; i * i <= o; i += 2) {
            if (o % i == 0) {
                sum += (seq_t)i;
                if (i != o / i) sum += (seq_t)(o / i);
            }
        }
        t[m] = sum * 24;
    }
    seq_t *Q = mem_new(seq_t, L);
    Q[0] = 1;
    A034608_cube(Q, L, 1);
    A034608_pent(Q, L, 1);
    A034608_cube(Q, L, 2);
    A034608_pent(Q, L, 2);
    seq_t *d = mem_new(seq_t, L);
    for (idx_t m = 1; m < L; m++) {
        idx_t N = m - 1;
        seq_t s = 0;
        for (idx_t i = 0; i <= N; i++) s += Q[i] * Q[N - i];
        d[m] = s;
    }
    seq_t *t2 = A034608_mul(t, t, L);
    seq_t *t4 = A034608_mul(t2, t2, L);
    seq_t *t6 = A034608_mul(t4, t2, L);
    seq_t *t10 = A034608_mul(t6, t4, L);
    seq_t *t14 = A034608_mul(t10, t4, L);
    seq_t *d2 = A034608_mul(d, d, L);
    seq_t *d3 = A034608_mul(d2, d, L);
    seq_t *p1 = A034608_mul(t10, d, L);
    seq_t *p2 = A034608_mul(t6, d2, L);
    seq_t *p3 = A034608_mul(t2, d3, L);
    seq_t *R = mem_new(seq_t, L);
    for (idx_t m = 0; m < L; m++) {
        R[m] = t14[m] - p1[m] * 336 + p2[m] * 25200 - p3[m] * 215040;
    }
    mem_free(t); mem_free(Q); mem_free(d);
    mem_free(t2); mem_free(t4); mem_free(t6); mem_free(t10); mem_free(t14);
    mem_free(d2); mem_free(d3); mem_free(p1); mem_free(p2); mem_free(p3);
    if (A034608_R) mem_free(A034608_R);
    A034608_R = R;
    A034608_rlen = L;
}

seq_t a(idx_t n) {
    if (n + 1 > A034608_rlen) {
        idx_t L = n + 1;
        if (A034608_rlen > 0 && 2 * A034608_rlen > L) L = 2 * A034608_rlen;
        A034608_build(L);
    }
    return A034608_R[n];
}
