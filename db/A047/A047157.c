/*
 * A047157  T(n,n+2), array T as in A047150.
 * https://oeis.org/A047157
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   T(h,k) = T(h-1,k) + [up-step (h,k-1)->(h,k) allowed]*T(h,k-1),
 *            T(0,k)=1, T(h,0)=1; a(n) = T(n,n+2) (up-step from (h,y)
 *            forbidden iff y = floor(5h/3) and 3 does not divide 5h)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 17, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t K = n + 2;
    seq_t *col = mem_new(seq_t, (size_t)K + 1);
    for (idx_t k = 0; k <= K; k++) col[k] = 1;
    for (idx_t h = 1; h <= n; h++) {
        idx_t r = (5 * h) % 3;
        idx_t fl = (5 * h) / 3;
        for (idx_t k = 1; k <= K; k++) {
            idx_t y = k - 1;
            bool allowed = (r == 0) || (y != fl);
            if (allowed) col[k] = col[k] + col[k - 1];
        }
    }
    seq_t res = col[K];
    mem_free(col);
    return res;
}
