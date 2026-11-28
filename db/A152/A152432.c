/*
 * A152432  Triangle read by rows, inverse binomial transform of A152431.
 * https://oeis.org/A152432
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = Sum_{j=k..n} (-1)^(n-j) * binomial(n,j) * A[j-k+1] *
 *            B[k], where B = Bell numbers (A000110), A[1]=B[1], A[m] = B[m] -
 *            Sum_{i=1..m-1} A[i]*B[m-i] (A152431 has T(r,c) =
 *            A[r-c+1]*B[c-1]); a(n) = T(r,k) with n = r(r+1)/2 + k
 * Range:     i8 n <= 24, i16 n <= 52, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - r * (r + 1) / 2;
    idx_t L = r + 1;
    idx_t m, i, j;

    seq_t *B = mem_new(seq_t, (size_t)L + 2);
    seq_t *A = mem_new(seq_t, (size_t)L + 2);
    seq_t *C = mem_new(seq_t, (size_t)L + 2);
    seq_t *D = mem_new(seq_t, (size_t)L + 2);

    /* Bell numbers via B[m] = Sum_{k<m} C(m-1,k) B[k] */
    C[0] = 1;
    B[0] = 1;
    for (m = 1; m <= L; ++m) {
        seq_t s = 0;
        for (i = 0; i < m; ++i)
            s += C[i] * B[i];
        B[m] = s;
        for (j = m; j >= 1; --j)
            C[j] += C[j - 1];
    }

    A[1] = B[1];
    for (m = 2; m <= L; ++m) {
        seq_t s = 0;
        for (i = 1; i < m; ++i)
            s += A[i] * B[m - i];
        A[m] = B[m] - s;
    }

    /* Pascal row r */
    D[0] = 1;
    for (m = 1; m <= r; ++m)
        for (j = m; j >= 1; --j)
            D[j] += D[j - 1];

    seq_t total = 0;
    for (j = k; j <= r; ++j) {
        seq_t term = D[j] * A[j - k + 1];
        if ((r - j) & 1)
            total -= term;
        else
            total += term;
    }
    total *= B[k];

    mem_free(B);
    mem_free(A);
    mem_free(C);
    mem_free(D);
    return total;
}
