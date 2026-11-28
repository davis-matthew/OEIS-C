/*
 * A202877  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of the symmetric matrix
 *          A202875; by antidiagonals.
 * https://oeis.org/A202877
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   row r (r >= 1), read by antidiagonals, lists the coefficients of
 *            * det(B_r - x*I) in ascending powers of x, where B_r = (L_r^T
 *            L_r)^(-1) and * L_r is the r X r lower-triangular Toeplitz
 *            matrix of s = (1,2,0,-1,0,0,...). * Because det(L_r) = 1, this
 *            polynomial is the reversal of the characteristic...
 * Range:     i8 n <= 16, i16 n <= 40, i32 n <= 49, i64 n <= 49, i128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t **A202877_rows = NULL;   /* rows[k] = descending coeffs of det(xI - M_k) */
static size_t A202877_R = 0;
static size_t A202877_cap = 0;

static long long A202877_s(size_t i)
{
    if (i == 0) return 1;
    if (i == 1) return 2;
    if (i == 3) return -1;
    return 0;
}

static void A202877_ensure(size_t r)
{
    size_t i, j, k, e;
    if (r <= A202877_R) return;
    if (r + 1 > A202877_cap) {
        size_t nc = (r + 1) * 2;
        seq_t **nr = (seq_t **)malloc(nc * sizeof(seq_t *));
        for (i = 0; i < nc; i++) nr[i] = NULL;
        for (i = 0; i < A202877_cap; i++) nr[i] = A202877_rows[i];
        if (A202877_rows) free(A202877_rows);
        A202877_rows = nr;
        A202877_cap = nc;
    }
    if (A202877_R == 0) {
        A202877_rows[0] = mem_new(seq_t, 1);
        A202877_rows[0][0] = 1;
    }

    size_t N = r;
    seq_t *M = mem_new(seq_t, N * N);
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            seq_t v = (seq_t)(A202877_s(i) * A202877_s(j));
            if (i > 0 && j > 0) v += M[(i - 1) * N + (j - 1)];
            M[i * N + j] = v;
        }

    seq_t *t = mem_new(seq_t, N + 2);
    seq_t *c = mem_new(seq_t, N + 1);
    seq_t *v = mem_new(seq_t, N + 1);
    seq_t *z = mem_new(seq_t, N + 1);

    for (k = A202877_R + 1; k <= r; k++) {
        size_t last = k - 1;
        seq_t *p = A202877_rows[k - 1];
        for (i = 0; i <= k; i++) t[i] = 0;
        t[0] = 1;
        t[1] = -M[last * N + last];
        for (i = 0; i < last; i++) { c[i] = M[i * N + last]; v[i] = c[i]; }
        for (e = 0; e + 2 <= k; e++) {
            seq_t d = 0;
            for (i = 0; i < last; i++) d += c[i] * v[i];
            t[e + 2] = -d;
            if (e + 3 <= k) {
                for (i = 0; i < last; i++) {
                    seq_t acc = 0;
                    for (j = 0; j < last; j++) {
                        long long di = (long long)i - (long long)j;
                        if (di > 3 || di < -3) continue; /* M is banded */
                        acc += M[i * N + j] * v[j];
                    }
                    z[i] = acc;
                }
                for (i = 0; i < last; i++) v[i] = z[i];
            }
        }
        seq_t *q = mem_new(seq_t, k + 1);
        for (i = 0; i <= k; i++) {
            seq_t acc = 0;
            for (j = 0; j < k && j <= i; j++) acc += t[i - j] * p[j];
            q[i] = acc;
        }
        A202877_rows[k] = q;
    }
    mem_free(M); mem_free(t); mem_free(c); mem_free(v); mem_free(z);
    A202877_R = r;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t r = 1;
    while (r * (r + 3) / 2 < n) r++;
    idx_t col = n - 1 - (r - 1) * (r + 2) / 2;
    A202877_ensure((size_t)r);
    return A202877_rows[r][col];
}
