/*
 * A034610  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 64.
 * https://oeis.org/A034610
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: t(x)^16 - 384*t(x)^12*d(x) + 38016*t(x)^8*d(x)^2 -
 *            743424*t(x)^4*d(x)^3 + 38016*d(x)^4, t = A004011 g.f., d =
 *            A002288 g.f
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 5, u64 n <= 11, u128 n <= 14,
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
    seq_t op = (seq_t)n;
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

/* fill D[0..L-1] with A002288 coefficients */
static void A002288_fill(seq_t *D, idx_t L) {
    seq_t *Q = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) Q[i] = 0;
    Q[0] = 1;
    A002288_mul_cube(Q, L, 1);
    A002288_mul_pent(Q, L, 1);
    A002288_mul_cube(Q, L, 2);
    A002288_mul_pent(Q, L, 2);
    D[0] = 0;
    for (idx_t k = 1; k < L; k++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= k - 1; i++) s += Q[i] * Q[k - 1 - i];
        D[k] = s;
    }
    mem_free(Q);
}

/* C = A*B truncated to length L */
static void ps_mul(seq_t *C, const seq_t *A, const seq_t *B, idx_t L) {
    for (idx_t k = 0; k < L; k++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= k; i++) s += A[i] * B[k - i];
        C[k] = s;
    }
}

static seq_t ps_coef(const seq_t *A, const seq_t *B, idx_t n) {
    seq_t s = 0;
    for (idx_t i = 0; i <= n; i++) s += A[i] * B[n - i];
    return s;
}

seq_t a(idx_t n) {
    idx_t L = n + 1;
    seq_t *t  = mem_new(seq_t, L);
    seq_t *d  = mem_new(seq_t, L);
    seq_t *t2 = mem_new(seq_t, L);
    seq_t *t4 = mem_new(seq_t, L);
    seq_t *t8 = mem_new(seq_t, L);
    seq_t *t12 = mem_new(seq_t, L);
    seq_t *d2 = mem_new(seq_t, L);
    seq_t *d3 = mem_new(seq_t, L);
    seq_t *d4 = mem_new(seq_t, L);
    seq_t *t16 = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) t[i] = A004011_a(i);
    A002288_fill(d, L);
    ps_mul(t2, t, t, L);
    ps_mul(t4, t2, t2, L);
    ps_mul(t8, t4, t4, L);
    ps_mul(t12, t8, t4, L);
    ps_mul(t16, t8, t8, L);
    ps_mul(d2, d, d, L);
    ps_mul(d3, d2, d, L);
    ps_mul(d4, d2, d2, L);

    seq_t pos = 0, neg = 0;
    pos += t16[n];
    pos += (seq_t)38016 * ps_coef(t8, d2, n);
    pos += (seq_t)38016 * d4[n];
    neg += (seq_t)384 * ps_coef(t12, d, n);
    neg += (seq_t)743424 * ps_coef(t4, d3, n);
    seq_t r = pos - neg;

    mem_free(t); mem_free(d); mem_free(t2); mem_free(t4); mem_free(t8);
    mem_free(t12); mem_free(d2); mem_free(d3); mem_free(d4); mem_free(t16);
    return r;
}
