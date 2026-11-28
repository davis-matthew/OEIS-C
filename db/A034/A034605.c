/*
 * A034605  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 44.
 * https://oeis.org/A034605
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. t(x)^11 - 264*t(x)^7*d(x) + 10296*t(x)^3*d(x)^2, t =
 *            A004011 g.f., d = A002288 g.f. (truncated power series, cached)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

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

/* truncated product of two series of length L (new array) */
static seq_t *A034605_mul(const seq_t *A, const seq_t *B, idx_t L) {
    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += A[j] * B[i - j];
        R[i] = s;
    }
    return R;
}

static seq_t A034605_tcoef(idx_t n) {
    if (n == 0) return 1;
    idx_t o = n;
    while (o % 2 == 0) o /= 2;
    seq_t sum = 0;
    for (idx_t i = 1; i * i <= o; i += 2) {
        if (o % i == 0) {
            sum += (seq_t)i;
            if (i != o / i) sum += (seq_t)(o / i);
        }
    }
    return sum * 24;
}

static seq_t *A034605_res = NULL;
static idx_t A034605_len = 0;

static void A034605_build(idx_t need) {
    idx_t L = need;
    if (A034605_len > 0 && 2 * A034605_len > L) L = 2 * A034605_len;
    seq_t *t = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) t[i] = A034605_tcoef(i);

    /* Q = prod (1-q^m)^4 (1-q^2m)^4 */
    seq_t *Q = mem_new(seq_t, L);
    Q[0] = 1;
    A002288_mul_cube(Q, L, 1);
    A002288_mul_pent(Q, L, 1);
    A002288_mul_cube(Q, L, 2);
    A002288_mul_pent(Q, L, 2);
    seq_t *Q2 = A034605_mul(Q, Q, L);
    seq_t *d = mem_new(seq_t, L);
    for (idx_t i = 1; i < L; i++) d[i] = Q2[i - 1];
    mem_free(Q);
    mem_free(Q2);

    seq_t *t2 = A034605_mul(t, t, L);
    seq_t *t3 = A034605_mul(t2, t, L);
    seq_t *t4 = A034605_mul(t2, t2, L);
    seq_t *t7 = A034605_mul(t4, t3, L);
    seq_t *t11 = A034605_mul(t7, t4, L);
    seq_t *t7d = A034605_mul(t7, d, L);
    seq_t *d2 = A034605_mul(d, d, L);
    seq_t *t3d2 = A034605_mul(t3, d2, L);

    seq_t *R = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++)
        R[i] = t11[i] + t3d2[i] * 10296 - t7d[i] * 264;

    mem_free(t); mem_free(d); mem_free(t2); mem_free(t3); mem_free(t4);
    mem_free(t7); mem_free(t11); mem_free(t7d); mem_free(d2); mem_free(t3d2);
    if (A034605_res) mem_free(A034605_res);
    A034605_res = R;
    A034605_len = L;
}

seq_t a(idx_t n) {
    if (n + 1 > A034605_len) A034605_build(n + 1);
    return A034605_res[n];
}
