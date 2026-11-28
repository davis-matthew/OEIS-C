/*
 * A026881  T(2n,n-4), T given by A026769.
 * https://oeis.org/A026881
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-4), T = A026769: T(r,0)=T(r,r)=1, T(2,1)=2; for
 *            r>=3, 1<=k<=r-1: T(r,k)=T(r-1,k-1)+T(r-2,k-1)+T(r-1,k) if
 *            k<=(r-1)/2, else T(r-1,k-1)+T(r-1,k)
 * Range:     u8 n <= 6, u16 n <= 8, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t K = n - 4;
    idx_t R = 2 * n;
    size_t len = (size_t)K + 1;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cu = mem_new(seq_t, len);
    seq_t result;

    for (idx_t r = 0; r <= R; ++r) {
        idx_t lim = (r < K) ? r : K;
        for (idx_t c = 0; c <= lim; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = (seq_t)1;
            } else if (r == 2 && c == 1) {
                v = (seq_t)2;
            } else {
                v = p1[c - 1] + p1[c];
                if (r >= 3 && c <= (r - 1) / 2)
                    v = v + p2[c - 1];
            }
            cu[c] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    result = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return result;
}
