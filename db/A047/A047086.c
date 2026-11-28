/*
 * A047086  a(n) = T(2*n+1, n), array T as in A047080.
 * https://oeis.org/A047086
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2*n+1, n), where T is A047080 with T(h,k) = T(h-1,k-1)
 *            + T(h-1,k) - T(h-4,k-2) for h >= 4, T(0,0)=1, T(1,0)=T(1,1)=1,
 *            T(2,0..2)=1, T(3,0..3)=1,2,2,1. (a(0)=1, a(1)=2, a(2)=5,
 *            a(3)=15)
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 19, u64 n <= 38, u128 n <= 74,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 1;
    idx_t H = 2 * n + 1;
    seq_t *r = mem_new(seq_t, 4 * w);
    if (r == NULL) return (seq_t)0;

    /* base rows 0..3, columns 0..n */
    r[0 * w + 0] = 1;
    {
        size_t k;
        for (k = 0; k <= 1 && k < w; k++) r[1 * w + k] = 1;
        for (k = 0; k <= 2 && k < w; k++) r[2 * w + k] = 1;
        if (w > 0) r[3 * w + 0] = 1;
        if (w > 1) r[3 * w + 1] = 2;
        if (w > 2) r[3 * w + 2] = 2;
        if (w > 3) r[3 * w + 3] = 1;
    }

    for (idx_t h = 4; h <= H; h++) {
        seq_t *cur = r + (size_t)(h % 4) * w;    /* holds row h-4, overwritten */
        seq_t *prev = r + (size_t)((h - 1) % 4) * w;
        for (size_t kk = w; kk-- > 0; ) {
            seq_t v = prev[kk];
            if (kk >= 1) v += prev[kk - 1];
            if (kk >= 2) v -= cur[kk - 2];
            cur[kk] = v;
        }
    }

    seq_t res = r[(size_t)(H % 4) * w + (size_t)n];
    mem_free(r);
    return res;
}
