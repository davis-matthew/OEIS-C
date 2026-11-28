/*
 * A105619  Matrix inverse of triangle A105615.
 * https://oeis.org/A105619
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = L(r,c), r = floor((sqrt(8n+1)-1)/2), c = n - r(r+1)/2,
 *            where L is the matrix inverse of the A105615 triangle T: T(r,r)
 *            = 1; T(r,k) = 2(k+1)T(r,k+1) + Sum_{j=1..r-k-1}
 *            T(j,0)*T(r,j+k+1) for r>k>=0; L(r,r) = 1; L(r,c) =
 *            -Sum_{m=c..r-1} T(r,m)*L(m,c)
 * Range:     i8 n <= 14, i16 n <= 27, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *L_data = NULL;
static idx_t L_rows = 0;

static void build_rows(idx_t rows)
{
    idx_t size = rows * (rows + 1) / 2;
    seq_t *T = mem_new(seq_t, size);
    seq_t *L = mem_new(seq_t, size);

    for (idx_t r = 0; r < rows; ++r) {
        idx_t s = r * (r + 1) / 2;
        T[s + r] = 1;
        for (idx_t kk = r; kk-- > 0;) {
            idx_t k = kk;
            seq_t sum = 0;
            for (idx_t j = 1; j + k + 1 <= r; ++j) {
                sum += T[j * (j + 1) / 2] * T[s + j + k + 1];
            }
            T[s + k] = T[s + k + 1] * (seq_t)(2 * (k + 1)) + sum;
        }
    }

    for (idx_t r = 0; r < rows; ++r) {
        idx_t s = r * (r + 1) / 2;
        L[s + r] = 1;
        for (idx_t c = 0; c < r; ++c) {
            seq_t sum = 0;
            for (idx_t m = c; m < r; ++m) {
                sum += T[s + m] * L[m * (m + 1) / 2 + c];
            }
            L[s + c] = -sum;
        }
    }

    mem_free(T);
    if (L_data != NULL) mem_free(L_data);
    L_data = L;
    L_rows = rows;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;

    if (r >= L_rows) {
        idx_t want = r + 1;
        if (want < 2 * L_rows) want = 2 * L_rows;
        if (want < 16) want = 16;
        build_rows(want);
    }
    return L_data[n];
}
