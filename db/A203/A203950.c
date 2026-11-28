/*
 * A203950  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of A203949.
 * https://oeis.org/A203950
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   row N lists the coefficients of det(M_N - x*I) in ascending
 *            powers of x, where M_N is the N-th principal submatrix of
 *            A203949 (M(i,j) = number of t <= min(i,j) with
 *            s(t)=s(t+|i-j|)=1, s = 1,1,0,1,1,0,...). The characteristic
 *            polynomial is found with the Faddeev-LeVerrier method; a(n) =
 *            (-1)^N * c...
 * Range:     i8 n <= 14, i16 n <= 54, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A203950_entry(idx_t i, idx_t j)
{
    idx_t m = (i < j) ? i : j;
    idx_t delta = (i > j) ? (i - j) : (j - i);
    seq_t val = 0;
    for (idx_t r = 1; r <= 2; ++r) {
        if (((r + (delta % 3)) % 3) != 0) {
            if (m >= r)
                val += (seq_t)(((m - r) / 3) + 1);
        }
    }
    return val;
}

seq_t a(idx_t n)
{
    idx_t idx = n - 1;
    idx_t r = 1;
    while (idx >= r + 1) {
        idx -= r + 1;
        r++;
    }
    int N = (int)r;
    int pos = (int)idx;

    seq_t *A = mem_new(seq_t, (size_t)N * N);
    seq_t *M = mem_new(seq_t, (size_t)N * N);
    seq_t *P = mem_new(seq_t, (size_t)N * N);
    seq_t *c = mem_new(seq_t, (size_t)N + 1);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            A[i * N + j] = A203950_entry((idx_t)(i + 1), (idx_t)(j + 1));

    c[N] = 1;
    for (int k = 1; k <= N; k++) {
        if (k > 1) {
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    M[i * N + j] = P[i * N + j];
        }
        for (int i = 0; i < N; i++)
            M[i * N + i] += c[N - k + 1];
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) {
                seq_t s = 0;
                for (int l = 0; l < N; l++)
                    s += A[i * N + l] * M[l * N + j];
                P[i * N + j] = s;
            }
        seq_t tr = 0;
        for (int i = 0; i < N; i++)
            tr += P[i * N + i];
        c[N - k] = -tr / k;
    }

    seq_t res = c[pos];
    if (N & 1)
        res = -res;
    mem_free(A);
    mem_free(M);
    mem_free(P);
    mem_free(c);
    return res;
}
