/*
 * A144304  Square array A(n,m), n>=0, m>=0, read by antidiagonals: A(n,m) =
 *          n-th number of the m-th iteration of the hyperbinomial transform
 *          on sequence A001858.
 * https://oeis.org/A144304
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,m) = Sum_{j=0..n} C(n,j)*(j+1)^(j-1)*A(n-j,m-1) for m>=1,
 *            with A(n,0) = A001858(n) = Sum_{j=0..n-1}
 *            C(n-1,j)*(j+1)^(j-1)*A(n-1-j,0), A(0,0)=1; read by
 *            antidiagonals: a(d(d+1)/2 + k) = A(k, d-k)
 * Range:     u8 n <= 18, u16 n <= 41, u32 n <= 75, u64 n <= 186,
 *            u128 n <= 461, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t d = 0;
    while ((d + 1) * (d + 2) / 2 <= n) d++;
    idx_t k = n - d * (d + 1) / 2;
    idx_t steps = d - k;
    size_t K = (size_t)k + 1;

    seq_t *C = mem_new(seq_t, K * K);
    seq_t *w = mem_new(seq_t, K);
    seq_t *cur = mem_new(seq_t, K);
    seq_t *nxt = mem_new(seq_t, K);

    for (size_t i = 0; i < K; i++) {
        C[i * K] = 1;
        for (size_t j = 1; j <= i; j++) {
            C[i * K + j] = C[(i - 1) * K + j - 1] + (j <= i - 1 ? C[(i - 1) * K + j] : (seq_t)0);
        }
    }
    w[0] = 1;
    for (size_t j = 1; j < K; j++) {
        seq_t r = 1;
        for (size_t t = 0; t + 1 < j; t++) r *= (seq_t)(j + 1);
        w[j] = r;
    }

    /* column 0: A001858 */
    cur[0] = 1;
    for (size_t i = 1; i < K; i++) {
        seq_t s = 0;
        for (size_t j = 0; j < i; j++) {
            s += C[(i - 1) * K + j] * w[j] * cur[i - 1 - j];
        }
        cur[i] = s;
    }

    for (idx_t st = 0; st < steps; st++) {
        for (size_t i = 0; i < K; i++) {
            seq_t s = 0;
            for (size_t j = 0; j <= i; j++) {
                s += C[i * K + j] * w[j] * cur[i - j];
            }
            nxt[i] = s;
        }
        seq_t *t = cur; cur = nxt; nxt = t;
    }

    seq_t res = cur[k];
    mem_free(C);
    mem_free(w);
    mem_free(cur);
    mem_free(nxt);
    return res;
}
