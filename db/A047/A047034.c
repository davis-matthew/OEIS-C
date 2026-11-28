/*
 * A047034  T(n,n-2), array T as in A047030.
 * https://oeis.org/A047034
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-2) of A047030: lattice paths (0,0)->(n,n-2) with
 *            unit up/right steps, none touching y=x/4 except at x=0 or x=n;
 *            computed by DP over columns
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 19, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t h = n;
    idx_t k = n - 2;
    seq_t *cur = mem_new(seq_t, k + 1);
    seq_t *nxt = mem_new(seq_t, k + 1);
    seq_t result;

    /* column x = 0: only up steps */
    for (idx_t y = 0; y <= k; ++y) cur[y] = (seq_t)1;

    for (idx_t x = 1; x <= h; ++x) {
        for (idx_t y = 0; y <= k; ++y) {
            seq_t val = 0;
            /* right step from (x-1, y): start must not be on the line (origin excepted) */
            bool origin = (x - 1 == 0 && y == 0);
            if (origin || 4 * y != x - 1)
                val += cur[y];
            /* up step from (x, y-1) */
            if (y > 0) {
                idx_t by = y - 1;
                if (4 * by != x && !(x >= 4 * by + 1 && x <= 4 * by + 3))
                    val += nxt[by];
            }
            nxt[y] = val;
        }
        seq_t *t = cur; cur = nxt; nxt = t;
    }
    result = cur[k];
    mem_free(cur);
    mem_free(nxt);
    return result;
}
