/*
 * A026652  a(n) = T(2n-1,n-1), T given by A026648.
 * https://oeis.org/A026652
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n-1), where T is A026648: T(n,0)=T(n,n)=1; for
 *            1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k
 *            odd, else T(n,k)=T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 16, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n;          /* columns 0..n-1 */
    size_t last = 2 * w - 1;       /* last row index */
    seq_t *p2 = mem_new(seq_t, w + 1);
    seq_t *p1 = mem_new(seq_t, w + 1);
    seq_t *cur = mem_new(seq_t, w + 1);
    seq_t res;
    size_t r, k;

    p1[0] = 1;                     /* row 0 */
    for (r = 1; r <= last; ++r) {
        size_t kmax = (r < w - 1) ? r : (w - 1);
        cur[0] = 1;
        for (k = 1; k <= kmax; ++k) {
            if (k == r) {
                cur[k] = 1;
            } else if ((r % 2 == 0) && (k % 2 == 1)) {
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            } else {
                cur[k] = p1[k - 1] + p1[k];
            }
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    res = p1[w - 1];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
