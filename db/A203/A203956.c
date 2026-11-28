/*
 * A203956  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of A203955.
 * https://oeis.org/A203956
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(r,k) = (-1)^r * [x^k] det(x*I - M_r), k = 0..r, where M_r is
 *            the r-th principal submatrix of A203955, M[i,j] =
 *            Sum_{t=1..min(i,j)} ((i-t) mod 3 + 1)*((j-t) mod 3 + 1). The
 *            characteristic polynomial coefficients are computed exactly with
 *            the Faddeev-LeVerrier recurrence; row r is read from the c...
 * Range:     i8 n <= 9, i16 n <= 20, i32 n <= 46, i64 n <= 46, i128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static void A203956_mul(const seq_t *A, const seq_t *B, seq_t *C, int N)
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            seq_t s = 0;
            for (int k = 0; k < N; k++) s += A[i * N + k] * B[k * N + j];
            C[i * N + j] = s;
        }
}

seq_t a(idx_t n)
{
    /* find row r: (r-1)(r+2)/2 < n <= r(r+3)/2 */
    idx_t r = 1;
    while ((r * (r + 3)) / 2 < n) r++;
    idx_t k0 = n - ((r - 1) * (r + 2)) / 2 - 1; /* 0..r, power of x */
    int N = (int)r;

    seq_t *A = mem_new(seq_t, (size_t)N * N);
    seq_t *Mk = mem_new(seq_t, (size_t)N * N);
    seq_t *P = mem_new(seq_t, (size_t)N * N);
    seq_t *c = mem_new(seq_t, (size_t)N + 1);

    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) {
            int m = i < j ? i : j;
            long long s = 0;
            for (int t = 1; t <= m; t++)
                s += (long long)((i - t) % 3 + 1) * (long long)((j - t) % 3 + 1);
            A[(i - 1) * N + (j - 1)] = (seq_t)s;
        }

    /* c[k] = coefficient of x^(N-k) in det(xI - A) */
    c[0] = 1;
    for (int i = 0; i < N * N; i++) P[i] = A[i];
    for (int k = 1; k <= N; k++) {
        if (k > 1) {
            for (int i = 0; i < N * N; i++) Mk[i] = P[i];
            for (int i = 0; i < N; i++) Mk[i * N + i] += c[k - 1];
            A203956_mul(A, Mk, P, N);
        }
        seq_t tr = 0;
        for (int i = 0; i < N; i++) tr += P[i * N + i];
        c[k] = -tr / k;
    }
    seq_t res = c[N - (int)k0];
    if (N & 1) res = -res;
    mem_free(A);
    mem_free(Mk);
    mem_free(P);
    mem_free(c);
    return res;
}
