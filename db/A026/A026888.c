/*
 * A026888  T(2n+1,n+2), T given by A026769.
 * https://oeis.org/A026888
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n+1, n+2), T = A026769: T(r,0)=T(r,r)=1; T(2,1)=2; for
 *            1<=k<=r-1: T(r,k)=T(r-1,k-1)+T(r-2,k-1)+T(r-1,k) if k<=(r-1)/2,
 *            else T(r-1,k-1)+T(r-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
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
    idx_t K = n + 2;
    size_t sz = (size_t)R + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cu = mem_new(seq_t, sz);
    seq_t res;

    /* row 0 */
    p1[0] = 1;
    for (idx_t r = 1; r <= R; ++r) {
        cu[0] = 1;
        cu[r] = 1;
        for (idx_t k = 1; k + 1 <= r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if (r >= 3 && k <= (r - 1) / 2)
                v += p2[k - 1];
            cu[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
