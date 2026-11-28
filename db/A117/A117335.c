/*
 * A117335  Matrix inverse of triangle A117334.
 * https://oeis.org/A117335
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = M(r,c) where M = inverse of lower unit-triangular A117334
 *            (T(0,0)=1, T(n,0)=-n, T(n,k)=Sum_{i=k..n} C(n,i)*T(i-1,k-1)); n
 *            = r(r+1)/2 + c
 * Range:     i8 n <= 15, i16 n <= 36, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;
    idx_t w = r + 1;

    seq_t *T = mem_new(seq_t, w * w);
    seq_t *B = mem_new(seq_t, w * w);
    seq_t *m = mem_new(seq_t, w);

    for (idx_t i = 0; i < w; i++) {
        B[i * w] = 1;
        for (idx_t j = 1; j <= i; j++)
            B[i * w + j] = B[(i - 1) * w + j - 1] + (j <= i - 1 ? B[(i - 1) * w + j] : (seq_t)0);
    }

    T[0] = 1;
    for (idx_t i = 1; i < w; i++) {
        T[i * w] = -(seq_t)i;
        for (idx_t k = 1; k <= i; k++) {
            seq_t s = 0;
            for (idx_t j = k; j <= i; j++)
                s += B[i * w + j] * T[(j - 1) * w + (k - 1)];
            T[i * w + k] = s;
        }
    }

    m[c] = 1;
    for (idx_t j = c + 1; j <= r; j++) {
        seq_t s = 0;
        for (idx_t l = c; l < j; l++)
            s += T[j * w + l] * m[l];
        m[j] = -s;
    }
    seq_t res = m[r];

    mem_free(T);
    mem_free(B);
    mem_free(m);
    return res;
}
