/*
 * A026884  T(2n,n+2), T given by A026769.
 * https://oeis.org/A026884
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n+2), T = A026769: T(r,0)=T(r,r)=1, T(2,1)=2; for
 *            r>=3, 1<=k<=r-1: T(r,k)=T(r-1,k-1)+T(r-2,k-1)+T(r-1,k) if
 *            k<=(r-1)/2, else T(r-1,k-1)+T(r-1,k)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n;
    idx_t col = n + 2;
    size_t sz = (size_t)R + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cu = mem_new(seq_t, sz);
    seq_t result;

    /* row 0 into p1 */
    p1[0] = (seq_t)1;
    if (R == 0) {
        result = p1[0];
    } else {
        for (idx_t r = 1; r <= R; ++r) {
            cu[0] = (seq_t)1;
            cu[r] = (seq_t)1;
            for (idx_t c = 1; c < r; ++c) {
                seq_t v;
                if (r == 2 && c == 1) {
                    v = (seq_t)2;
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
        result = p1[col];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return result;
}
