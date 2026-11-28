/*
 * A380256  Number of rooted binary normal unlabeled galled trees with n
 *          leaves and exactly 1 gall.
 * https://oeis.org/A380256
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. 1/(1-U) - 1/(1-U)^2 + U/(2*(1-U)^3) +
 *            U/(2*(1-U)*(1-U(x^2))), U = g.f. of A001190 (a(0)=0). Computed
 *            by truncated power series arithmetic
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 24, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A380256_conv(const seq_t *p, const seq_t *q, idx_t n) {
    seq_t *r = mem_new(seq_t, n + 1);
    for (idx_t k = 0; k <= n; k++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= k; j++) s = s + p[j] * q[k - j];
        r[k] = s;
    }
    return r;
}

/* reciprocal of 1 - W where W[0] = 0 */
static seq_t *A380256_inv(const seq_t *w, idx_t n) {
    seq_t *r = mem_new(seq_t, n + 1);
    r[0] = 1;
    for (idx_t k = 1; k <= n; k++) {
        seq_t s = 0;
        for (idx_t j = 1; j <= k; j++) s = s + w[j] * r[k - j];
        r[k] = s;
    }
    return r;
}

seq_t a(idx_t n) {
    seq_t *U = mem_new(seq_t, n + 2);
    U[0] = 0;
    U[1] = 1;
    for (idx_t i = 2; i <= n; i++) {
        seq_t result = 0;
        if (i % 2 == 1) {
            idx_t k = (i - 1) / 2;
            for (idx_t j = 1; j <= k; j++) result = result + U[j] * U[i - j];
        } else {
            idx_t k = i / 2;
            for (idx_t j = 1; j < k; j++) result = result + U[j] * U[i - j];
            seq_t ak = U[k];
            result = result + ak * (ak + 1) / 2;
        }
        U[i] = result;
    }
    seq_t *U2 = mem_new(seq_t, n + 1);
    for (idx_t i = 0; i <= n; i += 2) U2[i] = U[i / 2];

    seq_t *A = A380256_inv(U, n);
    seq_t *V = A380256_inv(U2, n);
    seq_t *A2 = A380256_conv(A, A, n);
    seq_t *A3 = A380256_conv(A2, A, n);
    seq_t *AV = A380256_conv(A, V, n);
    seq_t *T1 = A380256_conv(U, A3, n);
    seq_t *T2 = A380256_conv(U, AV, n);

    seq_t t = T1[n] + T2[n];
    seq_t res = A[n] + t / 2 - A2[n];

    mem_free(U); mem_free(U2); mem_free(A); mem_free(V);
    mem_free(A2); mem_free(A3); mem_free(AV); mem_free(T1); mem_free(T2);
    return res;
}
