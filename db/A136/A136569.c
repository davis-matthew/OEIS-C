/*
 * A136569  McKay-Thompson series of class 19A for the Monster group with a(0)
 *          = 3.
 * https://oeis.org/A136569
 *
 * Offset:    -1    (a(-1) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: x^(-1) * ( G(x)*G(x^19) + x^4*H(x)*H(x^19) )^3, where G()
 *            is the g.f. of A003114 and H() is the g.f. of A003106. G and H
 *            come from the Jacobi triple product identities G(x) * Sum_k
 *            (-1)^k x^(k(5k-3)/2) = Prod_{m>=1} (1-x^(5m)), H(x) * Sum_k
 *            (-1)^k x^(k(5k-1)/2) = Prod_{m>=1} (1-x^(5m)), whi...
 * Range:     u8 n <= 8, u16 n <= 25, u32 n <= 85, u64 n <= 297,
 *            u128 n <= 1087, big any n
 * Validated: full, pass, 10002 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A136569_G = NULL, *A136569_H = NULL, *A136569_F = NULL;
static seq_t *A136569_F2 = NULL, *A136569_C = NULL;
static idx_t A136569_len = 0, A136569_cap = 0;

static seq_t *A136569_grow(seq_t *p, idx_t oldcap, idx_t newcap) {
    seq_t *q = mem_new(seq_t, (size_t)newcap);
    idx_t i;
    for (i = 0; i < newcap; i++) q[i] = 0;
    for (i = 0; i < oldcap; i++) q[i] = p[i];
    if (p) mem_free(p);
    return q;
}

/* coefficient m of Prod_{j>=1}(1-x^(5j)) / Sum_k (-1)^k x^(k(5k-c)/2),
   given coefficients 0..m-1 already in A */
static seq_t A136569_rr(const seq_t *A, idx_t m, idx_t c) {
    seq_t pos = 0, neg = 0;
    idx_t k, j;
    if (m % 5 == 0) {
        idx_t t = m / 5;
        for (j = 0;; j++) {
            idx_t p1 = j * (3 * j - 1) / 2, p2 = j * (3 * j + 1) / 2;
            if (p1 > t) break;
            if (p1 == t) { if (j & 1) neg += 1; else pos += 1; }
            if (j > 0 && p2 == t) { if (j & 1) neg += 1; else pos += 1; }
        }
    }
    for (k = 1;; k++) {
        idx_t e1 = k * (5 * k - c) / 2, e2 = k * (5 * k + c) / 2;
        if (e1 > m) break;
        if (k & 1) {
            pos += A[m - e1];
            if (e2 <= m) pos += A[m - e2];
        } else {
            neg += A[m - e1];
            if (e2 <= m) neg += A[m - e2];
        }
    }
    return pos - neg;
}

static void A136569_extend(idx_t target) {
    idx_t m, i, j;
    if (target < A136569_len) return;
    if (target + 1 > A136569_cap) {
        idx_t nc = A136569_cap ? A136569_cap : 64;
        while (nc < target + 1) nc *= 2;
        A136569_G = A136569_grow(A136569_G, A136569_cap, nc);
        A136569_H = A136569_grow(A136569_H, A136569_cap, nc);
        A136569_F = A136569_grow(A136569_F, A136569_cap, nc);
        A136569_F2 = A136569_grow(A136569_F2, A136569_cap, nc);
        A136569_C = A136569_grow(A136569_C, A136569_cap, nc);
        A136569_cap = nc;
    }
    for (m = A136569_len; m <= target; m++) {
        seq_t *G = A136569_G, *H = A136569_H, *F = A136569_F;
        seq_t *F2 = A136569_F2, *C = A136569_C;
        seq_t s;
        G[m] = A136569_rr(G, m, 3);
        H[m] = A136569_rr(H, m, 1);

        s = 0;
        for (j = 0; 19 * j <= m; j++) s += G[m - 19 * j] * G[j];
        for (j = 0; 4 + 19 * j <= m; j++) s += H[m - 4 - 19 * j] * H[j];
        F[m] = s;

        s = 0;
        for (i = 0; 2 * i < m; i++) s += F[i] * F[m - i];
        s += s;
        if (m % 2 == 0) s += F[m / 2] * F[m / 2];
        F2[m] = s;

        s = 0;
        for (i = 0; i <= m; i++) s += F2[i] * F[m - i];
        C[m] = s;
    }
    A136569_len = target + 1;
}

seq_t a(idx_t n) {
    if (n < -1) return 0;
    A136569_extend(n + 1);
    return A136569_C[n + 1];
}
