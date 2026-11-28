/*
 * A059220  The array in A059219 read by antidiagonals in 'up' direction.
 * https://oeis.org/A059220
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl, nice
 * Formula:   array T(r,c) from A059219 (T(0,0)=1; on diagonal d=r+c the first
 *            cell is 0, odd d is filled upward adding the row sum, even d
 *            downward adding the column sum), read by antidiagonals from
 *            bottom-left upward: a(n) = T(d-j, j) where n-1 = d(d+1)/2 + j,
 *            0<=j<=d
 * Range:     u8 n <= 30, u16 n <= 55, u32 n <= 123, u64 n <= 300,
 *            u128 n <= 741, big any n
 * Validated: full, pass, 1326 terms through n = 1326 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t d = 0;
    while (m > d) { m -= d + 1; d++; }
    /* now target is j = m on diagonal d, cell (d-j, j) */
    size_t W = (size_t)d + 1;
    seq_t *grid = mem_new(seq_t, W * W);
    seq_t *rs = mem_new(seq_t, W);
    seq_t *cs = mem_new(seq_t, W);
    grid[0] = (seq_t)1;
    rs[0] = (seq_t)1;
    cs[0] = (seq_t)1;
    for (size_t dd = 1; dd <= (size_t)d; dd++) {
        seq_t prev = (seq_t)0;
        if (dd % 2 == 1) {
            /* up: from (dd,0) to (0,dd) */
            grid[dd * W + 0] = (seq_t)0;
            for (size_t c = 1; c <= dd; c++) {
                size_t r = dd - c;
                seq_t v = prev + rs[r];
                grid[r * W + c] = v;
                rs[r] += v;
                cs[c] += v;
                prev = v;
            }
        } else {
            /* down: from (0,dd) to (dd,0) */
            grid[0 * W + dd] = (seq_t)0;
            for (size_t r = 1; r <= dd; r++) {
                size_t c = dd - r;
                seq_t v = prev + cs[c];
                grid[r * W + c] = v;
                rs[r] += v;
                cs[c] += v;
                prev = v;
            }
        }
    }
    size_t j = (size_t)m;
    seq_t res = grid[((size_t)d - j) * W + j];
    mem_free(grid);
    mem_free(rs);
    mem_free(cs);
    return res;
}
