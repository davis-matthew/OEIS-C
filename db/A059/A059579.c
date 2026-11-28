/*
 * A059579  The array of A059578 read by antidiagonals in the 'up' direction.
 * https://oeis.org/A059579
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(d,p) = array cell (i=d-p+1, j=p) of A059578's array, with
 *            A059578 filled by antidiagonals d=i+j-1, bottom-left to
 *            top-right: cell(i,1)=1, cell(i,j)=previous cell on the diagonal
 *            + sum of row i + sum of column j so far. a(n) is read by
 *            antidiagonals with n = d(d-1)/2 + p, 1<=p<=d
 * Range:     u8 n <= 18, u16 n <= 42, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;

    /* find diagonal d and position p within it */
    idx_t d = 1;
    idx_t rem = n;
    while (rem > d) {
        rem -= d;
        d++;
    }
    idx_t p = rem;

    seq_t *rowSum = mem_new(seq_t, (size_t)(d + 2));
    seq_t *colSum = mem_new(seq_t, (size_t)(d + 2));
    seq_t result = 0;

    for (idx_t dd = 1; dd <= d; ++dd) {
        seq_t prev = 0;
        for (idx_t j = 1; j <= dd; ++j) {
            idx_t i = dd - j + 1;
            seq_t val;
            if (j == 1)
                val = 1;
            else
                val = prev + rowSum[i] + colSum[j];
            rowSum[i] += val;
            colSum[j] += val;
            prev = val;
            if (dd == d && j == p)
                result = val;
        }
    }

    mem_free(rowSum);
    mem_free(colSum);
    return result;
}
