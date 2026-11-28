/*
 * A055135  Matrix inverse of triangle A055134.
 * https://oeis.org/A055135
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = L(r,c), r = floor((sqrt(8n+1)-1)/2), c = n - r(r+1)/2,
 *            where L is the matrix inverse of the lower triangular matrix
 *            A055134, T(m,k) = C(m,k)*(m-1)^(m-k). It is computed by
 *            back-substitution: L(r,r) = 1, L(r,c) = -Sum_{j=c+1..r}
 *            L(r,j)*T(j,c)
 * Range:     i8 n <= 23, i16 n <= 48, i32 n <= 57, i64 n <= 57, i128 n <= 57,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 57 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A055135_T(const seq_t *pas, long long w, long long j, long long c)
{
    seq_t p = 1;
    seq_t base = (seq_t)(j - 1);
    for (long long e = 0; e < j - c; e++)
        p = p * base;
    return pas[j * w + c] * p;
}

seq_t a(idx_t n)
{
    long long r = 0;
    while ((idx_t)((r + 1) * (r + 2) / 2) <= n)
        r++;
    long long c0 = (long long)(n - (idx_t)(r * (r + 1) / 2));
    long long w = r + 1;

    seq_t *pas = mem_new(seq_t, w * w);
    for (long long i = 0; i <= r; i++) {
        pas[i * w + 0] = 1;
        for (long long k = 1; k <= i; k++)
            pas[i * w + k] = pas[(i - 1) * w + k - 1] + (k <= i - 1 ? pas[(i - 1) * w + k] : (seq_t)0);
    }

    seq_t *L = mem_new(seq_t, w);
    L[r] = 1;
    for (long long c = r - 1; c >= c0; c--) {
        seq_t s = 0;
        for (long long j = c + 1; j <= r; j++)
            s = s + L[j] * A055135_T(pas, w, j, c);
        L[c] = -s;
    }
    seq_t res = L[c0];
    mem_free(L);
    mem_free(pas);
    return res;
}
