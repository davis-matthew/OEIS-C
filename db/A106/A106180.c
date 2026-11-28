/*
 * A106180  Matrix inverse of number triangle A046854.
 * https://oeis.org/A106180
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, tabl
 * Formula:   T(n,k) = [x^n] (1-y)*y^k with y = x*(1-y^2), so c(n,k) = [x^n]
 *            y^k obeys c(0,0)=1, c(n,0)=0 for n>0, c(n,k) = c(n-1,k-1) -
 *            c(n-1,k+1) for k>=1, and T(n,k) = c(n,k) - c(n,k+1); a(m) reads
 *            T row by row
 * Range:     i8 n <= 61, i16 n <= 61, i32 n <= 61, i64 n <= 61, i128 n <= 61,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 61 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - r * (r + 1) / 2;

    size_t sz = (size_t)r + 4;
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    prev[0] = 1;
    for (idx_t row = 1; row <= r; ++row) {
        cur[0] = 0;
        for (idx_t j = 1; j <= row + 1; ++j) {
            cur[j] = prev[j - 1] - prev[j + 1];
        }
        for (idx_t j = row + 2; j < (idx_t)sz; ++j)
            cur[j] = 0;
        seq_t *t = prev;
        prev = cur;
        cur = t;
    }
    seq_t res = prev[k] - prev[k + 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
