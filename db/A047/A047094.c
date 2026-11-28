/*
 * A047094  T(n,n-3), array T as in A047089.
 * https://oeis.org/A047094
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-3), where T(h,k) is the array A047089: T(0,y) =
 *            T(x,0) = 1; T(x,y) = T(x-1,y) + (x == 2*y-1 ? 0 : T(x,y-1)) for
 *            x,y > 0
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 19, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)1;
    idx_t h = n;
    idx_t k = n - 3;
    seq_t *col = mem_new(seq_t, (size_t)k + 1);
    if (!col) return (seq_t)0;
    for (idx_t y = 0; y <= k; ++y) col[y] = (seq_t)1;
    for (idx_t x = 1; x <= h; ++x) {
        for (idx_t y = 1; y <= k; ++y) {
            if (x != 2 * y - 1)
                col[y] = col[y] + col[y - 1];
        }
    }
    seq_t r = col[k];
    mem_free(col);
    return r;
}
