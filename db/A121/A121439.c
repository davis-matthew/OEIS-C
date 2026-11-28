/*
 * A121439  Matrix inverse of triangle A121334, where A121334(n,k) = C(
 *          n*(n+1)/2 + n-k, n-k) for n>=k>=0.
 * https://oeis.org/A121439
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   A121439 = inverse of lower-triangular A121334, A121334(n,k) =
 *            C(n*(n+1)/2 + n-k, n-k); computed by forward substitution on
 *            column k: M(k,k)=1, M(i,k) = -Sum_{j=k..i-1} A121334(i,j)*M(j,k)
 * Range:     i8 n <= 9, i16 n <= 20, i32 n <= 52, i64 n <= 52, i128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;

    seq_t *v = mem_new(seq_t, (size_t)(r + 1));
    v[c] = 1;
    for (idx_t i = c + 1; i <= r; i++) {
        seq_t s = 0;
        idx_t tri = i * (i + 1) / 2;
        for (idx_t j = c; j < i; j++) {
            s += binomial(tri + (i - j), i - j) * v[j];
        }
        v[i] = -s;
    }
    seq_t res = v[r];
    mem_free(v);
    return res;
}
