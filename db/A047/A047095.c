/*
 * A047095  T(n,n+1), array T as in A047089.
 * https://oeis.org/A047095
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+1), T(0,y) = T(x,0) = 1, T(x,y) = T(x-1,y) + (x ==
 *            2y-1 ? 0 : T(x,y-1)) for x,y > 0 (A047089 array)
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 17, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t h = n;
    idx_t k = n + 1;
    seq_t *col = mem_new(seq_t, (size_t)k + 1);
    for (idx_t y = 0; y <= k; ++y)
        col[y] = (seq_t)1;
    for (idx_t x = 1; x <= h; ++x) {
        /* col[0] stays 1 */
        for (idx_t y = 1; y <= k; ++y) {
            if (x != 2 * y - 1)
                col[y] = col[y] + col[y - 1];
        }
    }
    seq_t result = col[k];
    mem_free(col);
    return result;
}
