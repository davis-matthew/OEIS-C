/*
 * A202675  Array: row n shows the coefficients of the characteristic
 *          polynomial of the n-th principal submatrix of the symmetric matrix
 *          A202674 based on (1,3,5,7,9,...); by antidiagonals.
 * https://oeis.org/A202675
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   Triangle read by rows; row n lists, for x^0..x^n, the
 *            coefficients of det(M_n - x*I), where M_n is the n-th principal
 *            submatrix of A202674 (M[i][j] = min(i,j)*(4*min^2 - 6(i+j)*min +
 *            12ij - 1)/3). Computed with the Faddeev-LeVerrier algorithm
 *            (exact integer arithmetic)
 * Range:     i8 n <= 9, i16 n <= 20, i32 n <= 42, i64 n <= 42, i128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A202675_M(idx_t i, idx_t j)
{
    idx_t k = (i < j) ? i : j;
    seq_t ii = (seq_t)i, jj = (seq_t)j, kk = (seq_t)k;
    seq_t numer = kk * ((seq_t)4 * kk * kk - (seq_t)6 * (ii + jj) * kk + (seq_t)12 * ii * jj - (seq_t)1);
    return numer / (seq_t)3;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t r = 1;
    while ((r * (r + 3)) / 2 < n) r++;
    idx_t prev = ((r - 1) * (r + 2)) / 2;
    idx_t m = n - prev - 1;  /* power of x, 0..r */

    int R = (int)r;
    seq_t *A = mem_new(seq_t, (size_t)R * R);
    seq_t *Mk = mem_new(seq_t, (size_t)R * R);
    seq_t *T = mem_new(seq_t, (size_t)R * R);
    seq_t *c = mem_new(seq_t, (size_t)R + 1);

    for (int i = 0; i < R; i++)
        for (int j = 0; j < R; j++)
            A[i * R + j] = A202675_M((idx_t)(i + 1), (idx_t)(j + 1));

    c[R] = 1;
    for (int k = 1; k <= R; k++) {
        /* Mk = A*Mk + c[R-k+1]*I */
        for (int i = 0; i < R; i++)
            for (int j = 0; j < R; j++) {
                seq_t s = 0;
                for (int l = 0; l < R; l++)
                    s += A[i * R + l] * Mk[l * R + j];
                T[i * R + j] = s;
            }
        for (int i = 0; i < R; i++)
            for (int j = 0; j < R; j++)
                Mk[i * R + j] = T[i * R + j] + ((i == j) ? c[R - k + 1] : (seq_t)0);
        /* trace(A*Mk) */
        seq_t tr = 0;
        for (int i = 0; i < R; i++)
            for (int l = 0; l < R; l++)
                tr += A[i * R + l] * Mk[l * R + i];
        c[R - k] = -tr / (seq_t)k;
    }

    seq_t res = c[(int)m];
    if (R & 1) res = -res;

    mem_free(A);
    mem_free(Mk);
    mem_free(T);
    mem_free(c);
    return res;
}
