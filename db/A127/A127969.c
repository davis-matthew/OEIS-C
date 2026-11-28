/*
 * A127969  Inverse of number triangle A127967.
 * https://oeis.org/A127969
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = T^{-1}(r,c), where T = A127967
 *            (T(r,c)=binomial(r-c/2,c/2) for even c, 0 for odd c<r,
 *            T(r,r)=1); computed by forward substitution on column c: X(c)=1,
 *            X(m) = -Sum_{k=c..m-1} T(m,k)*X(k)
 * Range:     i8 n <= 44, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 55 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;

    idx_t len = r - c + 1;
    seq_t *X = mem_new(seq_t, len);
    X[0] = 1;
    for (idx_t m = c + 1; m <= r; m++) {
        seq_t s = 0;
        for (idx_t k = c; k < m; k++) {
            if (k & 1) continue;
            seq_t t = binomial(m - (k >> 1), k >> 1);
            s += t * X[k - c];
        }
        X[m - c] = -s;
    }
    seq_t res = X[len - 1];
    mem_free(X);
    return res;
}
