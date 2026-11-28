/*
 * A026886  T(2n,n+4), T given by A026769.
 * https://oeis.org/A026886
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n+4), T = A026769: T(n,0)=T(n,n)=1; T(2,1)=2; for
 *            n>=3, 1<=k<=n-1: T(n,k) = T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if
 *            k<=(n-1)/2, else T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 17, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t R = (size_t)(2 * n);
    size_t C = (size_t)(n + 4);
    size_t w = R + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cu = mem_new(seq_t, w);
    seq_t res;

    p2[0] = 1;              /* row 0 */
    p1[0] = 1; p1[1] = 1;   /* row 1 */
    if (R == 0) { res = p2[C]; }
    else if (R == 1) { res = p1[C]; }
    else {
        for (size_t r = 2; r <= R; ++r) {
            cu[0] = 1;
            cu[r] = 1;
            for (size_t c = 1; c < r; ++c) {
                seq_t v = p1[c - 1] + p1[c];
                if (r >= 3 && c <= (r - 1) / 2)
                    v = v + p2[c - 1];
                cu[c] = v;
            }
            seq_t *t = p2;
            p2 = p1;
            p1 = cu;
            cu = t;
        }
        res = p1[C];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
