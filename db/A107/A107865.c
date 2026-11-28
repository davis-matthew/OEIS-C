/*
 * A107865  Matrix inverse of triangle A107862.
 * https://oeis.org/A107865
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   A107865 = matrix inverse of triangle A107862, where A107862(n,k)
 *            = binomial((n-k)*(n+k+1)/2, n-k). Computed by forward
 *            substitution: M(k,k)=1, M(n,k) = -Sum_{j=k..n-1}
 *            A107862(n,j)*M(j,k)
 * Range:     i8 n <= 14, i16 n <= 27, i32 n <= 51, i64 n <= 51, i128 n <= 51,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 51 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

static seq_t A107865_T(idx_t n, idx_t j)
{
    idx_t d = n - j;
    idx_t N = (d * (n + j + 1)) / 2;
    return binomial(N, d);
}

seq_t a(idx_t n)
{
    idx_t lo = 0, hi = n + 1, mid;
    /* largest r with r(r+1)/2 <= n */
    while (lo < hi) {
        mid = lo + (hi - lo + 1) / 2;
        if (mid * (mid + 1) / 2 <= n) lo = mid; else hi = mid - 1;
    }
    idx_t r = lo;
    idx_t c = n - r * (r + 1) / 2;

    idx_t len = r - c + 1;
    seq_t *m = mem_new(seq_t, (size_t)len);
    m[0] = 1;
    for (idx_t i = 1; i < len; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j < i; j++)
            s += A107865_T(c + i, c + j) * m[j];
        m[i] = -s;
    }
    seq_t res = m[len - 1];
    mem_free(m);
    return res;
}
