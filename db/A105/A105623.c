/*
 * A105623  Matrix square-root of triangle A105615.
 * https://oeis.org/A105623
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = S(r,c), the matrix square root S of A105615 (S*S = T, S
 *            lower triangular with unit diagonal), read by rows; S(i,j) =
 *            (T(i,j) - Sum_{k=j+1..i-1} S(i,k)*S(k,j))/2 for i>j, S(i,i)=1. T
 *            = A105615: T(r,r)=1, T(r,k) = 2(k+1)T(r,k+1) + Sum_{j=1..r-k-1}
 *            T(j,0)*T(r,j+k+1)
 * Range:     u8 n <= 14, u16 n <= 20, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static idx_t A105623_tri(idx_t r) { return r * (r + 1) / 2; }

seq_t a(idx_t n)
{
    static seq_t *T = NULL;
    static seq_t *S = NULL;
    static idx_t rows = 0;

    idx_t row = 0;
    while (A105623_tri(row + 1) <= n) row++;
    idx_t col = n - A105623_tri(row);

    if (row >= rows) {
        idx_t size = A105623_tri(row + 1);
        T = mem_resize(seq_t, T, size);
        S = mem_resize(seq_t, S, size);
        for (idx_t r = rows; r <= row; r++) {
            idx_t s = A105623_tri(r);
            T[s + r] = 1;
            S[s + r] = 1;
            for (idx_t kk = r; kk-- > 0;) {
                idx_t k = kk;
                seq_t sum = (seq_t)(2 * (k + 1)) * T[s + k + 1];
                for (idx_t j = 1; j + k + 1 <= r; j++) {
                    sum += T[A105623_tri(j)] * T[s + j + k + 1];
                }
                T[s + k] = sum;
            }
            for (idx_t jj = r; jj-- > 0;) {
                idx_t j = jj;
                seq_t sum = 0;
                for (idx_t k = j + 1; k < r; k++) {
                    sum += S[s + k] * S[A105623_tri(k) + j];
                }
                S[s + j] = (T[s + j] - sum) / 2;
            }
        }
        rows = row + 1;
    }
    return S[A105623_tri(row) + col];
}
