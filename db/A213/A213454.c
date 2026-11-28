/*
 * A213454  a(n) = A001253(n)/2.
 * https://oeis.org/A213454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001253(n)/2, where A001253(n) = G_5(n) - G_4(n) counts
 *            permutations of [n] whose longest monotone run has length 5
 *            (computed by DP; values kept halved)
 * Range:     u8 n <= 7, u16 n <= 9, u32 n <= 13, u64 n <= 21, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A213454_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A213454_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

/* out[i] = G(i)/2 for 2 <= i <= N (out[1] = 0, cancels in differences) */
static void A213454_run_dp(idx_t N, idx_t m, seq_t *out) {
    idx_t W = N + 2;
    seq_t *U = A213454_alloc_zero(W * m);
    seq_t *V = A213454_alloc_zero(W * m);
    seq_t *T = A213454_alloc_zero(W);
    seq_t *P = A213454_alloc_zero(W);
    seq_t *acc = A213454_alloc_zero(m);
    idx_t i, j, r, l;

    out[1] = 0;
    if (N >= 2) {
        U[2 * m + 0] = 1;
        out[2] = 1;
    }
    for (i = 2; i < N; i++) {
        P[0] = 0;
        for (j = 1; j <= i; j++) {
            seq_t s = 0;
            for (l = 0; l < m; l++) s += U[j * m + l];
            T[j] = s;
            P[j] = P[j - 1] + s;
        }
        for (l = 0; l < m; l++) acc[l] = 0;
        seq_t total = 0;
        for (r = 1; r <= i + 1; r++) {
            if (r >= 2)
                for (l = 0; l < m; l++) acc[l] += U[(r - 1) * m + l];
            V[r * m + 0] = P[i] - P[i + 1 - r];
            total += V[r * m + 0];
            for (l = 1; l < m; l++) {
                V[r * m + l] = acc[l - 1];
                total += V[r * m + l];
            }
        }
        out[i + 1] = total;
        seq_t *tmp = U; U = V; V = tmp;
    }
    A213454_release(U, W * m);
    A213454_release(V, W * m);
    A213454_release(T, W);
    A213454_release(P, W);
    A213454_release(acc, m);
}

static seq_t *A213454_cache = NULL;
static idx_t A213454_cached = 0;

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (n > A213454_cached) {
        idx_t N = n;
        seq_t *g5 = A213454_alloc_zero(N + 1);
        seq_t *g4 = A213454_alloc_zero(N + 1);
        seq_t *c = A213454_alloc_zero(N + 1);
        idx_t i;
        A213454_run_dp(N, 4, g5);
        A213454_run_dp(N, 3, g4);
        for (i = 1; i <= N; i++) c[i] = g5[i] - g4[i];
        A213454_release(g5, N + 1);
        A213454_release(g4, N + 1);
        if (A213454_cache) A213454_release(A213454_cache, A213454_cached + 1);
        A213454_cache = c;
        A213454_cached = N;
    }
    return A213454_cache[n];
}
