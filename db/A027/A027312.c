/*
 * A027312  a(n) = Sum_{k=0..n+2} (k+1) * A026323(n, k).
 * https://oeis.org/A027312
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+2} (k+1)*T(n,k), where T = A026323 triangle:
 *            T(0,0)=1, T(0,1)=T(0,2)=0; for m>=1: T(m,0)=1,
 *            T(m,1)=T(m-1,0)+T(m-1,1), T(m,k)=T(m-1,k-2)+T(m-1,k-1)+T(m-1,k)
 *            for 2<=k<=m+1, T(m,m+2)=T(m-1,m)+T(m-1,m+1)
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 18, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t len = N + 4;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    prev[0] = 1;
    for (size_t m = 1; m <= N; ++m) {
        for (size_t k = 0; k < len; ++k) cur[k] = 0;
        cur[0] = 1;
        cur[1] = prev[0] + prev[1];
        for (size_t k = 2; k <= m + 1; ++k)
            cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        cur[m + 2] = prev[m] + prev[m + 1];
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = 0;
    for (size_t k = 0; k <= N + 2; ++k)
        s += (seq_t)(k + 1) * prev[k];
    mem_free(prev);
    mem_free(cur);
    return s;
}
