/*
 * A026883  T(2n,n+1), T given by A026769.
 * https://oeis.org/A026883
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n+1), T = A026769: T(n,0)=T(n,n)=1; T(2,1)=2; for
 *            n>=3, 1<=k<=n-1: T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if
 *            k<=(n-1)/2, else T(n,k)=T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n;
    idx_t K = n + 1;
    size_t sz = (size_t)R + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cu = mem_new(seq_t, sz);
    p1[0] = (seq_t)1; /* row 0 */
    for (idx_t r = 1; r <= R; ++r) {
        for (idx_t c = 0; c <= r; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = (seq_t)1;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                v = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                v = p1[c - 1] + p1[c];
            }
            cu[c] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    seq_t res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
