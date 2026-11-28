/*
 * A026889  T(2n+1,n+3), T given by A026769.
 * https://oeis.org/A026889
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n+1, n+3), T = A026769 (T(n,0)=T(n,n)=1, T(2,1)=2; for
 *            n>=3, 1<=k<=n-1: T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if
 *            k<=(n-1)/2, else T(n-1,k-1)+T(n-1,k))
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n + 1;
    idx_t K = n + 3;
    size_t w = (size_t)R + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    seq_t res;

    /* row 0 into p1 */
    p1[0] = (seq_t)1;
    if (R == 0) {
        res = p1[0];
        mem_free(p2); mem_free(p1); mem_free(cur);
        return res;
    }
    for (idx_t r = 1; r <= R; ++r) {
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        for (idx_t c = 1; c < r; ++c) {
            if (r == 2) {
                cur[c] = (seq_t)2;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                cur[c] = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                cur[c] = p1[c - 1] + p1[c];
            }
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    res = (K <= R) ? p1[K] : (seq_t)0;
    mem_free(p2); mem_free(p1); mem_free(cur);
    return res;
}
