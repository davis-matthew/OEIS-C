/*
 * A287206  Triangle read by rows: T(n,k) is the number of direct sum
 *          decompositions of a finite vector space of n dimensions over GF(2)
 *          that have exactly k subspaces of dimension 1, n>=0, 0<=k<=n.
 * https://oeis.org/A287206
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = [unordered k-sets of independent vectors in GF(2)^n] *
 *            2^(k(n-k)) * T(n-k,0), where T(m,0) = (1/m) * Sum_{j=2..m} j *
 *            2^(j(m-j)) * [m,j]_2 * T(m-j,0), T(0,0)=1. Equivalent to e.g.f.
 *            exp(Sum_{r>=2} u^r/A002884(r) + t*u); a(n) is read from the
 *            triangle by rows
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 27, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t w = r + 1;

    seq_t *G = mem_new(seq_t, w * w);   /* Gaussian binomials [m,j]_2 */
    seq_t *b = mem_new(seq_t, w);       /* b[m] = T(m,0) */
    idx_t m, j;
    for (m = 0; m <= r; m++) {
        G[m * w + 0] = 1;
        for (j = 1; j <= m; j++) {
            seq_t v = G[(m - 1) * w + (j - 1)];
            if (j <= m - 1) {
                seq_t t = G[(m - 1) * w + j];
                t <<= j;
                v += t;
            }
            G[m * w + j] = v;
        }
    }
    b[0] = 1;
    for (m = 1; m <= r; m++) {
        seq_t sum = 0;
        for (j = 2; j <= m; j++) {
            seq_t t = G[m * w + j];
            t <<= (j * (m - j));
            t *= (seq_t)j;
            t *= b[m - j];
            sum += t;
        }
        b[m] = sum / (seq_t)m;
    }

    /* number of unordered k-sets of independent vectors in GF(2)^r */
    seq_t S = 1;
    for (j = 1; j <= k; j++) {
        seq_t p = 1;
        p <<= r;
        seq_t q = 1;
        q <<= (j - 1);
        S = S * (p - q) / (seq_t)j;
    }
    seq_t res = S;
    res <<= (k * (r - k));
    res *= b[r - k];

    mem_free(G);
    mem_free(b);
    return res;
}
