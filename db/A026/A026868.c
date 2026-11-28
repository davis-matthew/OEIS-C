/*
 * A026868  T(2n+1,n+4), T given by A026747.
 * https://oeis.org/A026868
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n+1, n+4), T from A026747: T(m,0)=T(m,m)=1; for m>=2,
 *            1<=k<=m-1: T(m,k) = T(m-1,k-1)+T(m-2,k-1)+T(m-1,k) if m even and
 *            k<=m/2, else T(m-1,k-1)+T(m-1,k)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 2 * n + 1;
    idx_t c = n + 4;
    size_t sz = (size_t)r + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    seq_t res;

    /* row 1 in p1, row 0 in p2 */
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;

    for (idx_t m = 2; m <= r; ++m) {
        cur[0] = 1;
        cur[m] = 1;
        bool even = ((m & 1) == 0);
        for (idx_t k = 1; k + 1 <= m; ++k) {
            if (even && k <= m / 2) {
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
    res = p1[c];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
