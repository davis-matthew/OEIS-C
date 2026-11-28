/*
 * A026751  a(n) = T(2n-1,n-1), T given by A026747.
 * https://oeis.org/A026751
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n-1), T given by A026747: T(m,0)=T(m,m)=1; for
 *            1<=k<=m-1, T(m,k) = T(m-1,k-1)+T(m-2,k-1)+T(m-1,k) if m even and
 *            k<=m/2, else T(m-1,k-1)+T(m-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 29, u128 n <= 58,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n - 1;
    idx_t c = n - 1;
    seq_t *p2 = mem_new(seq_t, c + 2);
    seq_t *p1 = mem_new(seq_t, c + 2);
    seq_t *cur = mem_new(seq_t, c + 2);
    for (idx_t m = 0; m <= R; ++m) {
        idx_t lim = (m < c) ? m : c;
        cur[0] = 1;
        for (idx_t k = 1; k <= lim; ++k) {
            if (k == m) {
                cur[k] = 1;
            } else if ((m & 1) == 0 && k <= m / 2) {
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
    seq_t res = p1[c];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
