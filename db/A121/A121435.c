/*
 * A121435  Matrix inverse of triangle A122175, where A122175(n,k) = C(
 *          k*(k+1)/2 + n-k, n-k) for n>=k>=0.
 * https://oeis.org/A121435
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T = inverse of lower-triangular A122175, where A122175(n,k) =
 *            C(k(k+1)/2 + n-k, n-k). Computed by forward substitution on
 *            column k: T(k,k) = 1, T(m,k) = -Sum_{j=k}^{m-1}
 *            A122175(m,j)*T(j,k)
 * Range:     i8 n <= 20, i16 n <= 36, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    idx_t len = r - k + 1;
    seq_t *col = mem_new(seq_t, len);
    col[0] = 1;
    for (idx_t m = k + 1; m <= r; m++) {
        seq_t s = 0;
        for (idx_t j = k; j < m; j++) {
            idx_t d = m - j;
            s += binomial(j * (j + 1) / 2 + d, d) * col[j - k];
        }
        col[m - k] = -s;
    }
    seq_t res = col[len - 1];
    mem_free(col);
    return res;
}
