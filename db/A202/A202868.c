/*
 * A202868  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of the symmetric matrix
 *          A115216; by antidiagonals.
 * https://oeis.org/A202868
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   a(n) = coefficient of x^k in det(A_r - x*I), where n = r(r+1)/2
 *            + k, 0<=k<=r, and A_r is the r X r principal submatrix of the
 *            symmetric matrix A115216, A(i,j) = sum_{t=0..min(i,j)-1}
 *            2^(i+j-2-2t). Computed by the Faddeev-LeVerrier algorithm
 * Range:     i8 n <= 11, i16 n <= 35, i32 n <= 50, i64 n <= 50, i128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A202868_entry(idx_t i, idx_t j)
{
    /* i,j 1-based; triangle row r=i+j-2, position min(i,j)-1 */
    idx_t r = i + j - 2;
    idx_t m = (i < j ? i : j) - 1;
    seq_t s = 0;
    for (idx_t t = 0; t <= m; t++) {
        s += ((seq_t)1) << (unsigned)(r - 2 * t);
    }
    return s;
}

static void A202868_mul(const seq_t *X, const seq_t *Y, seq_t *Z, idx_t N)
{
    for (idx_t i = 0; i < N; i++)
        for (idx_t j = 0; j < N; j++) {
            seq_t s = 0;
            for (idx_t l = 0; l < N; l++)
                s += X[i * N + l] * Y[l * N + j];
            Z[i * N + j] = s;
        }
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t N = r;

    seq_t *A = mem_new(seq_t, N * N);
    seq_t *M = mem_new(seq_t, N * N);
    seq_t *P = mem_new(seq_t, N * N);
    seq_t *c = mem_new(seq_t, N + 1);

    for (idx_t i = 0; i < N; i++)
        for (idx_t j = 0; j < N; j++)
            A[i * N + j] = A202868_entry(i + 1, j + 1);

    c[N] = 1;
    /* M_0 = 0 */
    for (idx_t kk = 1; kk <= N; kk++) {
        A202868_mul(A, M, P, N);
        for (idx_t i = 0; i < N; i++)
            P[i * N + i] += c[N - kk + 1];
        for (idx_t i = 0; i < N * N; i++) M[i] = P[i];
        A202868_mul(A, M, P, N);
        seq_t tr = 0;
        for (idx_t i = 0; i < N; i++) tr += P[i * N + i];
        c[N - kk] = -tr / (seq_t)kk;
    }

    seq_t res = c[k];
    if (N & 1) res = -res;

    mem_free(A);
    mem_free(M);
    mem_free(P);
    mem_free(c);
    return res;
}
