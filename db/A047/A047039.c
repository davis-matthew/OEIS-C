/*
 * A047039  T(2n,n), array T as in A047030.
 * https://oeis.org/A047039
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n) of A047030: number of unit up/right lattice paths
 *            from (0,0) to (2n,n) with no step touching y=x/4 except at x=0
 *            or x=2n; computed by DP over a column of size n+1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t H = 2 * n, K = n;
    seq_t *col = mem_new(seq_t, (size_t)K + 1);
    for (idx_t x = 0; x <= H; ++x) {
        for (idx_t y = 0; y <= K; ++y) {
            if (x == 0 && y == 0) { col[0] = 1; continue; }
            seq_t val = 0;
            if (x > 0) {
                idx_t lx = x - 1, ly = y;
                bool ok = !(((lx != 0) || (ly != 0)) && (4 * ly == lx));
                if (ok) val += col[y];
            }
            if (y > 0) {
                idx_t bx = x, by = y - 1;
                bool ok = !(((bx != 0) || (by != 0)) && (4 * by == bx));
                if (ok && !(x >= 4 * by + 1 && x <= 4 * by + 3))
                    val += col[y - 1];
            }
            col[y] = val;
        }
    }
    seq_t r = col[K];
    mem_free(col);
    return r;
}
