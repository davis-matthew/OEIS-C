/*
 * A157898  Triangle read by rows: inverse binomial transform of A059576.
 * https://oeis.org/A157898
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = Sum_{j=k..n} (-1)^(n-j)*binomial(n,j)*A059576(j,k),
 *            read by rows; a(m) = T(n,k) with m = n(n+1)/2 + k
 * Range:     u8 n <= 49, u16 n <= 130, u32 n <= 423, u64 n <= 1325,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t m)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m) ++r;
    idx_t k = m - r * (r + 1) / 2;

    size_t dim = (size_t)r + 1;
    seq_t *S = mem_new(seq_t, dim * dim);
    seq_t *U = mem_new(seq_t, dim * dim);
    seq_t *C = mem_new(seq_t, dim);

    for (size_t i = 0; i < dim; ++i) {
        for (size_t j = 0; j < dim; ++j) {
            size_t id = i * dim + j;
            if (i == 0 && j == 0) {
                U[id] = (seq_t)1;
                S[id] = (seq_t)1;
                continue;
            }
            seq_t up = (i > 0) ? S[(i - 1) * dim + j] : (seq_t)0;
            seq_t lf = (j > 0) ? S[i * dim + j - 1] : (seq_t)0;
            seq_t ul = (i > 0 && j > 0) ? S[(i - 1) * dim + j - 1] : (seq_t)0;
            seq_t u = up + lf - ul;
            U[id] = u;
            S[id] = u + u;
        }
    }

    C[0] = (seq_t)1;
    for (size_t j = 1; j < dim; ++j)
        C[j] = C[j - 1] * (seq_t)(r - j + 1) / (seq_t)j;

    seq_t pos = 0, neg = 0;
    for (idx_t j = k; j <= r; ++j) {
        seq_t term = C[j] * U[(size_t)(j - k) * dim + (size_t)k];
        if (((r - j) & 1) == 0) pos += term;
        else neg += term;
    }
    seq_t res = pos - neg;

    mem_free(S);
    mem_free(U);
    mem_free(C);
    return res;
}
