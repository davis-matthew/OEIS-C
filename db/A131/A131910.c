/*
 * A131910  Central terms of triangle A131909.
 * https://oeis.org/A131910
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A131909(2n,n); A131909: T(0,0)=1, T(m,0)=T(m-1,m-1),
 *            T(m,1)=T(m-1,0), T(m,k)=T(m-1,k-2)+T(m-1,k-1) for m>=k>1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 18, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t R = (size_t)(2 * n);
    seq_t *prev = mem_new(seq_t, R + 2);
    seq_t *cur = mem_new(seq_t, R + 2);
    prev[0] = 1;
    for (size_t i = 1; i <= R; ++i) {
        cur[0] = prev[i - 1];
        cur[1] = prev[0];
        for (size_t j = 2; j <= i; ++j)
            cur[j] = prev[j - 2] + prev[j - 1];
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[(size_t)n];
    mem_free(prev);
    mem_free(cur);
    return res;
}
