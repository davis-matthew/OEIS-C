/*
 * A047155  T(n,n-3), array T as in A047150.
 * https://oeis.org/A047155
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-3) where T(h,k) = T(h-1,k) + [k>0 and up-step
 *            (h,k-1)->(h,k) does not cross y=5x/3]*T(h,k-1), T(0,0)=1 (array
 *            A047150)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 19, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static inline bool A047155_up_allowed(idx_t h, idx_t y)
{
    idx_t r = (5 * h) % 3;
    if (r == 0)
        return true;
    return (3 * y) != (5 * h - r);
}

seq_t a(idx_t n)
{
    if (n < 3)
        return (seq_t)0;
    idx_t K = n - 3;
    seq_t *col = mem_new(seq_t, (size_t)n + 1);
    /* k = 0: all ones */
    for (idx_t h = 0; h <= n; ++h)
        col[h] = (seq_t)1;
    for (idx_t k = 1; k <= K; ++k) {
        /* col[h] holds T(h,k-1); update in place to T(h,k) */
        seq_t left = (seq_t)0;
        for (idx_t h = 0; h <= n; ++h) {
            seq_t v = left;
            if (A047155_up_allowed(h, k - 1))
                v += col[h];
            col[h] = v;
            left = v;
        }
    }
    seq_t res = col[n];
    mem_free(col);
    return res;
}
