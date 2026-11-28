/*
 * A026882  T(2n,n-3), T given by A026769.
 * https://oeis.org/A026882
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-3), T = A026769: T(n,0)=T(n,n)=1, T(2,1)=2; for
 *            n>=3, 1<=k<=n-1: T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if
 *            k<=(n-1)/2, else T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    size_t m = (size_t)(n - 3);
    size_t W = m + 1;
    seq_t *p2 = mem_new(seq_t, W);
    seq_t *p1 = mem_new(seq_t, W);
    seq_t *cu = mem_new(seq_t, W);
    size_t R = (size_t)(2 * n);
    for (size_t r = 0; r <= R; ++r) {
        for (size_t c = 0; c < W; ++c) {
            seq_t v;
            if (c > r) v = (seq_t)0;
            else if (c == 0 || c == r) v = (seq_t)1;
            else if (r == 2 && c == 1) v = (seq_t)2;
            else {
                v = p1[c - 1] + p1[c];
                if (c <= (r - 1) / 2) v = v + p2[c - 1];
            }
            cu[c] = v;
        }
        seq_t *t = p2; p2 = p1; p1 = cu; cu = t;
    }
    seq_t res = p1[m];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
