/*
 * A193604  Augmentation of the triangle A055248. See Comments.
 * https://oeis.org/A193604
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   q(0)=[1]; q(n,x) = Sum_{i=0}^{n-1} q(n-1)_i * x^i * p(n-i,x),
 *            where p(r,x) = Sum_m T(r,m) x^m is row r of A055248, T(r,m) =
 *            Sum_{j=m}^{r} binomial(r,j). a(n) is the flattened triangle of
 *            the coefficient rows q(n,x)
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A193604_build_T(size_t R)
{
    size_t w = R + 1;
    seq_t *T = mem_new(seq_t, w * w);
    T[0] = 1;
    for (size_t r = 1; r <= R; ++r) {
        T[r * w + 0] = T[(r - 1) * w + 0] * 2;
        for (size_t m = 1; m <= r; ++m) {
            seq_t up = (m <= r - 1) ? T[(r - 1) * w + m] : (seq_t)0;
            T[r * w + m] = up + T[(r - 1) * w + m - 1];
        }
    }
    return T;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t kk = n - r * (r + 1) / 2;

    size_t R = (size_t)r;
    size_t w = R + 1;
    seq_t *T = A193604_build_T(R);
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    prev[0] = 1;

    for (size_t row = 1; row <= R; ++row) {
        for (size_t k = 0; k <= row; ++k) {
            seq_t sum = 0;
            size_t imax = (k < row - 1) ? k : (row - 1);
            for (size_t i = 0; i <= imax; ++i)
                sum += prev[i] * T[(row - i) * w + (k - i)];
            cur[k] = sum;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t res = prev[(size_t)kk];
    mem_free(T);
    mem_free(prev);
    mem_free(cur);
    return res;
}
