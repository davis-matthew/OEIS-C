/*
 * A047154  T(n,n-2), array T as in A047150.
 * https://oeis.org/A047154
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-2) where T(h,k) = T(h-1,k) + [k>0 and the up-step
 *            (h,k-1)->(h,k) does not cross y=5x/3]*T(h,k-1), T(0,k) = 1,
 *            T(h,0) = 1 (array of A047150); the up-step is forbidden iff
 *            3(k-1) = 5h - ((5h) mod 3) with 5h not divisible by 3
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static bool A047154_up_allowed(idx_t h, idx_t y)
{
    idx_t r = (5 * h) % 3;
    if (r == 0)
        return true;
    return (3 * y) != (5 * h - r);
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)0;
    idx_t K = n - 2;
    seq_t *col = mem_new(seq_t, (size_t)K + 1);
    for (idx_t k = 0; k <= K; k++)
        col[k] = (seq_t)1;
    for (idx_t h = 1; h <= n; h++) {
        for (idx_t k = 1; k <= K; k++) {
            if (A047154_up_allowed(h, k - 1))
                col[k] = col[k] + col[k - 1];
        }
    }
    seq_t res = col[K];
    mem_free(col);
    return res;
}
