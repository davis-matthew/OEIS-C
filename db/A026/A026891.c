/*
 * A026891  a(n) = T(n,m) + T(n,m+1) + ... + T(n,n), m=[ (n+1)/2 ], T given by
 *          A026769.
 * https://oeis.org/A026891
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=m..r} T(r,k), r=n-1, m=floor((r+1)/2)=floor(n/2),
 *            T = A026769 triangle (rows from 0); T(r,0)=T(r,r)=1, T(2,1)=2,
 *            T(r,k)=T(r-1,k-1)+T(r-2,k-1)+T(r-1,k) if k<=(r-1)/2 else
 *            T(r-1,k-1)+T(r-1,k)
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = n - 1;
    idx_t m = (R + 1) / 2;
    seq_t *p2 = mem_new(seq_t, (size_t)R + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)R + 2);
    seq_t *cur = mem_new(seq_t, (size_t)R + 2);
    for (idx_t r = 0; r <= R; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (idx_t k = 1; k + 1 <= r; ++k) {
            if (r >= 3 && k <= (r - 1) / 2)
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    /* last computed row is in p1 */
    seq_t s = 0;
    for (idx_t k = m; k <= R; ++k) s += p1[k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
