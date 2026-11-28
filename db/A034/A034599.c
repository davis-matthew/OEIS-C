/*
 * A034599  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 20.
 * https://oeis.org/A034599
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] (t(x)^5 - 120*t(x)*d(x)), t = A004011 g.f. (1 +
 *            24*Sum_{k>=1} (Sum_{d|k, d odd} d) x^k), d = A002288 g.f. =
 *            x*Product_{m>=1} (1-x^m)^8*(1-x^(2m))^8
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 9, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static void A034599_mul_cube(seq_t *T, idx_t L, idx_t s) {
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

static void A034599_mul_pent(seq_t *T, idx_t L, idx_t s) {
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

static void A034599_conv(const seq_t *x, const seq_t *y, seq_t *z, idx_t L) {
    for (idx_t n = 0; n < L; n++) {
        seq_t s = 0;
        for (idx_t k = 0; k <= n; k++) s += x[k] * y[n - k];
        z[n] = s;
    }
}

static seq_t *A034599_memo = NULL;
static idx_t A034599_len = 0;

static void A034599_build(idx_t L) {
    seq_t *Q = mem_new(seq_t, L);
    seq_t *A = mem_new(seq_t, L);
    seq_t *D = mem_new(seq_t, L);
    seq_t *A2 = mem_new(seq_t, L);
    seq_t *A4 = mem_new(seq_t, L);
    seq_t *A5 = mem_new(seq_t, L);
    seq_t *DA = mem_new(seq_t, L);
    Q[0] = 1;
    A034599_mul_cube(Q, L, 1);
    A034599_mul_pent(Q, L, 1);
    A034599_mul_cube(Q, L, 2);
    A034599_mul_pent(Q, L, 2);
    /* d(k) = sum Q(i) Q(k-1-i) */
    for (idx_t k = 1; k < L; k++) {
        seq_t s = 0;
        for (idx_t i = 0; i < k; i++) s += Q[i] * Q[k - 1 - i];
        D[k] = s;
    }
    /* A = 1 + 24 * sum of odd divisors */
    for (idx_t e = 1; e < L; e += 2)
        for (idx_t m = 1; e * m < L; m++)
            A[e * m] += (seq_t)e;
    for (idx_t k = 1; k < L; k++) A[k] = A[k] * 24;
    A[0] = 1;
    A034599_conv(A, A, A2, L);
    A034599_conv(A2, A2, A4, L);
    A034599_conv(A4, A, A5, L);
    A034599_conv(D, A, DA, L);
    if (A034599_memo) mem_free(A034599_memo);
    A034599_memo = mem_new(seq_t, L);
    for (idx_t k = 0; k < L; k++)
        A034599_memo[k] = A5[k] - DA[k] * 120;
    A034599_len = L;
    mem_free(Q); mem_free(A); mem_free(D); mem_free(A2);
    mem_free(A4); mem_free(A5); mem_free(DA);
}

seq_t a(idx_t n) {
    if (n >= A034599_len) {
        idx_t want = n + n / 4 + 32;
        A034599_build(want);
    }
    return A034599_memo[n];
}
