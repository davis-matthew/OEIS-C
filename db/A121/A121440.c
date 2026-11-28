/*
 * A121440  Matrix inverse of triangle A121335, where A121335(n,k) = C(
 *          n*(n+1)/2 + n-k + 1, n-k) for n>=k>=0.
 * https://oeis.org/A121440
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = T(r,k) with r the largest integer with r(r+1)/2 <= n, k =
 *            n - r(r+1)/2, where T = inverse of the lower triangular matrix
 *            A(i,j) = C(i(i+1)/2 + i-j + 1, i-j); T(i,i) = 1, T(i,k) =
 *            -Sum_{j=k..i-1} A(i,j)*T(j,k)
 * Range:     i8 n <= 9, i16 n <= 20, i32 n <= 52, i64 n <= 52, i128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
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
    while ((idx_t)((r + 1) * (r + 2) / 2) <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t w = r + 1;

    seq_t *L = mem_new(seq_t, w * w);
    /* only column k is needed */
    L[k * w + k] = 1;
    for (idx_t i = k + 1; i <= r; i++) {
        seq_t s = 0;
        idx_t tri = i * (i + 1) / 2;
        for (idx_t j = k; j < i; j++) {
            seq_t A = binomial(tri + (i - j) + 1, i - j);
            s += A * L[j * w + k];
        }
        L[i * w + k] = -s;
    }
    seq_t res = L[r * w + k];
    mem_free(L);
    return res;
}
