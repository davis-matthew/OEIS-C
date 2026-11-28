/*
 * A117427  Triangle T, read by rows, equal to the matrix square of triangle
 *          A117418; also equals a column bisection of triangle A117418:
 *          column 2k+1 of T^(1/2) equals column k of T.
 * https://oeis.org/A117427
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A117418(n+k+1, 2*k+1), where A117418 is the triangle
 *            with T(n,0)=T(n,n)=1, T(n,2k+1)=Sum_{j=0..n-2k-1}
 *            T(n-k-1,k+j)*T(k+j,k), T(n,2k)=Sum_{j=0..n-2k}
 *            T(n-k,k+j)*T(k-1+j,k-1)
 * Range:     u8 n <= 21, u16 n <= 45, u32 n <= 136, u64 n <= 353,
 *            u128 n <= 1081, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t **A117427_tri = NULL;
static size_t A117427_rows = 0;

static void A117427_ensure(idx_t r)
{
    if ((idx_t)A117427_rows > r) return;
    for (idx_t m = A117427_rows; m <= r; ++m) {
        A117427_tri = (seq_t **)realloc(A117427_tri, (size_t)(m + 1) * sizeof(seq_t *));
        A117427_tri[m] = mem_new(seq_t, (size_t)(m + 1));
        for (idx_t k = 0; k <= m; ++k) {
            if (k == 0 || k == m) {
                A117427_tri[m][k] = (seq_t)1;
                continue;
            }
            idx_t c = k / 2;
            seq_t sum = 0;
            if (k & 1) {
                for (idx_t j = 0; j <= m - 2 * c - 1; ++j)
                    sum += A117427_tri[m - c - 1][c + j] * A117427_tri[c + j][c];
            } else {
                for (idx_t j = 0; j <= m - 2 * c; ++j)
                    sum += A117427_tri[m - c][c + j] * A117427_tri[c - 1 + j][c - 1];
            }
            A117427_tri[m][k] = sum;
        }
    }
    A117427_rows = (size_t)r + 1;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t k = n;
    while (k > r) {
        k -= r + 1;
        r++;
    }
    idx_t N = r + k + 1;
    A117427_ensure(N);
    return A117427_tri[N][2 * k + 1];
}
