/*
 * A275345  Characteristic polynomials of a square matrix based on A051731
 *          where A051731(1,N)=1 and A051731(N,N)=0 and where N=size of
 *          matrix, analogous to the Redheffer matrix.
 * https://oeis.org/A275345
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   row N (N >= 0) of the triangle lists the coefficients, in
 *            ascending powers of x, of det(A_N - x*I), where A_N is the N x N
 *            lower-triangular matrix A051731 (A(i,k) = 1 if k|i) with A(1,N)
 *            set to 1 and A(N,N) set to 0 (for N > 1); a(n) = coefficient
 *            [x^j] in row N, where n = N*(N+1)/2 + j. The coef...
 * Range:     i8 n <= 44, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= (uint64_t)n) r++;
    uint64_t j = (uint64_t)n - r * (r + 1) / 2;
    if (r == 0) return (seq_t)1;
    int N = (int)r;

    seq_t *A = mem_new(seq_t, N * N);
    seq_t *M = mem_new(seq_t, N * N);
    seq_t *T = mem_new(seq_t, N * N);
    seq_t *c = mem_new(seq_t, N + 1);

    for (int i = 1; i <= N; i++)
        for (int k = 1; k <= N; k++) {
            int v = (k <= i && i % k == 0) ? 1 : 0;
            A[(i - 1) * N + (k - 1)] = (seq_t)v;
        }
    A[0 * N + (N - 1)] = (seq_t)1;
    if (N > 1) A[(N - 1) * N + (N - 1)] = (seq_t)0;

    c[N] = (seq_t)1;
    for (int k = 1; k <= N; k++) {
        /* M_k = A * M_{k-1} + c[N-k+1] * I, with M_0 = 0 */
        for (int p = 0; p < N; p++)
            for (int q = 0; q < N; q++) {
                seq_t s = 0;
                if (k > 1)
                    for (int m = 0; m < N; m++)
                        if (A[p * N + m] != 0) s += M[m * N + q];
                if (p == q) s += c[N - k + 1];
                T[p * N + q] = s;
            }
        for (int p = 0; p < N * N; p++) M[p] = T[p];
        seq_t tr = 0;
        for (int p = 0; p < N; p++)
            for (int m = 0; m < N; m++)
                if (A[p * N + m] != 0) tr += M[m * N + p];
        c[N - k] = -tr / (seq_t)k;
    }

    /* det(A - xI) = (-1)^N det(xI - A) */
    seq_t res = c[j];
    if (N & 1) res = -res;

    mem_free(A);
    mem_free(M);
    mem_free(T);
    mem_free(c);
    return res;
}
