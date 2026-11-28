/*
 * A113288  Matrix inverse of triangle A113287.
 * https://oeis.org/A113288
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = M(r,c), r = row of n, c = n - r(r+1)/2, where M is the
 *            matrix inverse of the unit lower triangular T = A113287,
 *            computed by forward substitution: M(c,c) = 1, M(i,c) =
 *            -Sum_{k=c..i-1} T(i,k)*M(k,c). T(r,c) = w(r-2,c) + 2*w(r-1,c)
 *            for r > c, w(p,c) = Sum_{i=0..min(p,c)} (i+1)(p-i+1)(-1)^(p-i...
 * Range:     i8 n <= 27, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static idx_t A113288_row(idx_t n)
{
    idx_t low = 0, high = n, mid, r = 0;
    while (low <= high) {
        mid = low + (high - low) / 2;
        if (mid * (mid + 1) / 2 <= n) { r = mid; low = mid + 1; }
        else { if (mid == 0) break; high = mid - 1; }
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t r = A113288_row(n);
    idx_t c = n - r * (r + 1) / 2;
    if (r == c) return (seq_t)1;

    size_t W = (size_t)r + 1;
    seq_t *B = mem_new(seq_t, W * W);   /* Pascal triangle */
    seq_t *w = mem_new(seq_t, W * W);   /* w[p][q] */
    seq_t *M = mem_new(seq_t, W);       /* column c of inverse */

    for (size_t i = 0; i < W; i++) {
        B[i * W] = (seq_t)1;
        for (size_t j = 1; j <= i; j++) {
            B[i * W + j] = B[(i - 1) * W + j - 1] + (j <= i - 1 ? B[(i - 1) * W + j] : (seq_t)0);
        }
    }
    for (size_t p = 0; p + 1 < W; p++) {
        for (size_t q = 0; q <= p; q++) {
            seq_t sum = 0;
            for (size_t i = 0; i <= q; i++) {
                seq_t term = B[(p - i) * W + (q - i)];
                term *= (seq_t)(i + 1);
                term *= (seq_t)(p - i + 1);
                if (((p - i) & 1) != 0) term = -term;
                sum += term;
            }
            w[p * W + q] = sum;
        }
    }

    size_t cc = (size_t)c, rr = (size_t)r;
    M[cc] = (seq_t)1;
    for (size_t i = cc + 1; i <= rr; i++) {
        seq_t s = 0;
        for (size_t k = cc; k < i; k++) {
            seq_t t = 0;
            if (i >= 2 && k <= i - 2) t += w[(i - 2) * W + k];
            if (i >= 1 && k <= i - 1) t += (seq_t)2 * w[(i - 1) * W + k];
            s += t * M[k];
        }
        M[i] = -s;
    }
    seq_t res = M[rr];
    mem_free(B);
    mem_free(w);
    mem_free(M);
    return res;
}
