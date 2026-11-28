/*
 * A121436  Matrix inverse of triangle A122176, where A122176(n,k) = C(
 *          k*(k+1)/2 + n-k + 1, n-k) for n>=k>=0.
 * https://oeis.org/A121436
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = T(r,k), n = r(r+1)/2 + k, where T is the matrix inverse
 *            of the unit lower triangular M(n,k) = C(k*(k+1)/2 + n-k + 1,
 *            n-k); computed by forward substitution T(m,k) = -Sum_{j=k..m-1}
 *            M(m,j)*T(j,k), T(k,k) = 1
 * Range:     i8 n <= 14, i16 n <= 35, i32 n <= 77, i64 n <= 189,
 *            i128 n <= 464, big any n
 * Validated: full, pass, 1081 terms through n = 1080 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A121436_M(idx_t nn, idx_t j)
{
    idx_t m = nn - j;
    seq_t top = (seq_t)j * ((seq_t)j + 1) / 2 + 1;
    seq_t res = 1;
    for (idx_t i = 1; i <= m; ++i) {
        res = res * (top + (seq_t)i) / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 0, k = n;
    while (k > r) {
        k -= r + 1;
        r++;
    }
    idx_t len = r - k + 1;
    seq_t *t = mem_new(seq_t, (size_t)len);
    t[0] = 1;
    for (idx_t m = 1; m < len; ++m) {
        seq_t s = 0;
        for (idx_t j = 0; j < m; ++j) {
            s += A121436_M(k + m, k + j) * t[j];
        }
        t[m] = -s;
    }
    seq_t result = t[len - 1];
    mem_free(t);
    return result;
}
