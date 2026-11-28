/*
 * A176469  A symmetrical triangle:q=4;c(n,q)=Product[1 - q^i, {i, 1,
 *          n}];t(n,m,q)=A060187(n,m)-c(n,q)/(c(m,q)*c(n-m,q))+1.
 * https://oeis.org/A176469
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, uned
 * Formula:   a(n) = T(r,k) with n = r(r+1)/2 + k, 0<=k<=r; T(r,k) =
 *            A060187(r+1,k+1) - [r,k]_q + 1, where q=4 and [r,k]_q is the
 *            Gaussian binomial c(r,q)/(c(k,q)*c(r-k,q)), computed by [i,j] =
 *            [i-1,j-1] + q^j*[i-1,j]
 * Range:     i8 n <= 16, i16 n <= 22, i32 n <= 39, i64 n <= 40, i128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;

    /* Eulerian numbers of type B, row r+1 (1-indexed entries) */
    seq_t *E = mem_new(seq_t, r + 3);
    for (idx_t i = 1; i <= r + 1; ++i) {
        for (idx_t j = i - 1; j >= 2; --j)
            E[j] = (seq_t)(2 * i - 2 * j + 1) * E[j - 1] + (seq_t)(2 * j - 1) * E[j];
        E[1] = 1;
        E[i] = 1;
    }

    /* Gaussian binomials with q = 4, row r */
    seq_t *G = mem_new(seq_t, r + 2);
    seq_t *P = mem_new(seq_t, r + 2);
    P[0] = 1;
    for (idx_t j = 1; j <= r; ++j) P[j] = P[j - 1] * 4;
    G[0] = 1;
    for (idx_t i = 1; i <= r; ++i) {
        G[i] = 1;
        for (idx_t j = i - 1; j >= 1; --j)
            G[j] = G[j - 1] + P[j] * G[j];
    }

    seq_t res = E[k + 1] - G[k] + 1;
    mem_free(E);
    mem_free(G);
    mem_free(P);
    return res;
}
