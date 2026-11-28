/*
 * A202671  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of the symmetric matrix
 *          A202670 based on A000290 (the squares); by antidiagonals.
 * https://oeis.org/A202671
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   row r lists the coefficients (ascending in x) of p(r,x) =
 *            det(M_r - x*I), where M_r is the r-th principal submatrix of
 *            A202670, M[i][j] = Sum_{t=1..min(i,j)} t^2*(|i-j|+t)^2; row r
 *            has r+1 terms, and the code computes the coefficients with the
 *            Faddeev-LeVerrier recurrence
 * Range:     i8 n <= 6, i16 n <= 14, i32 n <= 40, i64 n <= 40, i128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A202671_entry(long long i, long long j)
{
    long long p = i < j ? i : j;
    long long d = i > j ? i - j : j - i;
    seq_t s = 0;
    for (long long t = 1; t <= p; t++) {
        seq_t u = (seq_t)t * ((seq_t)t + (seq_t)d);
        s += u * u;
    }
    return s;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    /* locate row r and position j in the row */
    long long r = 1;
    long long pos = (long long)n; /* 1-based position among all terms */
    while (pos > r + 1) { pos -= (r + 1); r++; }
    long long j = pos - 1; /* power of x, 0..r */

    int N = (int)r;
    seq_t *A = mem_new(seq_t, (size_t)N * N);
    seq_t *Mk = mem_new(seq_t, (size_t)N * N);
    seq_t *T = mem_new(seq_t, (size_t)N * N);
    seq_t *c = mem_new(seq_t, (size_t)N + 1);
    for (int x = 0; x < N; x++)
        for (int y = 0; y < N; y++)
            A[x * N + y] = A202671_entry(x + 1, y + 1);
    c[N] = 1;
    /* Mk starts as zero matrix (M_0) */
    for (int k = 1; k <= N; k++) {
        /* T = A * Mk + c[N-k+1] * I */
        for (int x = 0; x < N; x++)
            for (int y = 0; y < N; y++) {
                seq_t s = 0;
                for (int z = 0; z < N; z++)
                    s += A[x * N + z] * Mk[z * N + y];
                if (x == y) s += c[N - k + 1];
                T[x * N + y] = s;
            }
        for (int q = 0; q < N * N; q++) Mk[q] = T[q];
        /* c[N-k] = -tr(A*Mk)/k */
        seq_t tr = 0;
        for (int x = 0; x < N; x++)
            for (int z = 0; z < N; z++)
                tr += A[x * N + z] * Mk[z * N + x];
        c[N - k] = -tr / k;
    }
    seq_t res = c[j];
    if (N & 1) res = -res;
    mem_free(A); mem_free(Mk); mem_free(T); mem_free(c);
    return res;
}
