/*
 * A102317  Row sums of triangle A102316.
 * https://oeis.org/A102317
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T(n,0)=1, T(n,n)=T(n,n-1),
 *            T(n,k) = T(n,k-1) + (k+1)*T(n-1,k) for n>k>0 (triangle A102316)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 9, u64 n <= 15, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *prev = mem_new(seq_t, (size_t)n + 1);
    seq_t *cur = mem_new(seq_t, (size_t)n + 1);
    seq_t sum = 0;
    for (idx_t r = 0; r <= n; ++r) {
        cur[0] = 1;
        if (r > 0) {
            for (idx_t k = 1; k < r; ++k)
                cur[k] = cur[k - 1] + (seq_t)(k + 1) * prev[k];
            cur[r] = cur[r - 1];
        }
        if (r == n) {
            for (idx_t k = 0; k <= r; ++k)
                sum += cur[k];
        } else {
            seq_t *t = prev; prev = cur; cur = t;
        }
    }
    mem_free(prev);
    mem_free(cur);
    return sum;
}
