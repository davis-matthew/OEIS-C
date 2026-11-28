/*
 * A117425  Triangle T, read by rows, formed by a column bisection of triangle
 *          A117418: column k of T equals column 2*k of A117418.
 * https://oeis.org/A117425
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) is read row by row from T(n,k) = A117418(n+k, 2*k), where
 *            A117418 is the triangle with T(n,0)=T(n,n)=1,
 *            T(n,2c+1)=Sum_{j=0..n-2c-1} T(n-c-1,c+j)*T(c+j,c),
 *            T(n,2c)=Sum_{j=0..n-2c} T(n-c,c+j)*T(c-1+j,c-1)
 * Range:     u8 n <= 22, u16 n <= 56, u32 n <= 137, u64 n <= 379,
 *            u128 n <= 1129, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t **A117418_tri = NULL;
static size_t A117418_rows = 0;

static void A117418_build(size_t R)
{
    if (R < A117418_rows) return;
    A117418_tri = (seq_t **)realloc(A117418_tri, (R + 1) * sizeof(seq_t *));
    for (size_t m = A117418_rows; m <= R; ++m) {
        A117418_tri[m] = mem_new(seq_t, m + 1);
        for (size_t k = 0; k <= m; ++k) {
            if (k == 0 || k == m) {
                A117418_tri[m][k] = (seq_t)1;
                continue;
            }
            size_t c = k / 2;
            seq_t sum = 0;
            if (k & 1) {
                for (size_t j = 0; j + 2 * c + 1 <= m; ++j)
                    sum += A117418_tri[m - c - 1][c + j] * A117418_tri[c + j][c];
            } else {
                for (size_t j = 0; j + 2 * c <= m; ++j)
                    sum += A117418_tri[m - c][c + j] * A117418_tri[c - 1 + j][c - 1];
            }
            A117418_tri[m][k] = sum;
        }
    }
    A117418_rows = R + 1;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t off = n;
    while (off > r) {
        off -= r + 1;
        r++;
    }
    size_t row = (size_t)(r + off);
    A117418_build(row);
    return A117418_tri[row][2 * (size_t)off];
}
