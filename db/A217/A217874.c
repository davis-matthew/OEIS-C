/*
 * A217874  Table A142978 (figurate numbers for n-dimensional cross polytope)
 *          extended by a top row.
 * https://oeis.org/A217874
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = T(r,c-1) + T(r-1,c-1) + T(r-1,c) for r,c >= 1, with
 *            T(0,c) = 1 and T(r,0) = 1 if r is even, else 0. a(n) reads T by
 *            antidiagonals: antidiagonal d lists T(0,d), T(1,d-1), ...,
 *            T(d,0)
 * Range:     u8 n <= 47, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <math.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    /* find d with d(d+1)/2 <= n < (d+1)(d+2)/2 */
    idx_t d = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    while (d * (d + 1) / 2 > n) --d;
    while ((d + 1) * (d + 2) / 2 <= n) ++d;
    idx_t p = n - d * (d + 1) / 2;   /* row */
    idx_t c = d - p;                 /* column */
    size_t C = (size_t)c, R = (size_t)p;

    seq_t *row = mem_new(seq_t, C + 1);
    for (size_t j = 0; j <= C; ++j) row[j] = (seq_t)1;
    for (size_t r = 1; r <= R; ++r) {
        seq_t prevold = row[0];
        row[0] = (r % 2 == 0) ? (seq_t)1 : (seq_t)0;
        for (size_t j = 1; j <= C; ++j) {
            seq_t tmp = row[j];
            row[j] = row[j - 1] + prevold + tmp;
            prevold = tmp;
        }
    }
    seq_t res = row[C];
    mem_free(row);
    return res;
}
