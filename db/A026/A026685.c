/*
 * A026685  T(2n-1,n-1), T given by A026681.
 * https://oeis.org/A026685
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n-1), T = A026681: T(m,0)=T(m,m)=1; for m>=2,
 *            1<=k<=m-1, T(m,k)=T(m-1,k-1)+T(m-1,k) if k or m-k is 2h with
 *            1<=h<=floor(m/4), else T(m,k)=T(m-1,k-1)+T(m-2,k-1)+T(m-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t r = 2 * n - 1;
    idx_t len = r + 1;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cu = mem_new(seq_t, len);
    p1[0] = 1;
    for (idx_t m = 1; m <= r; ++m) {
        idx_t M = 2 * (m / 4);
        cu[0] = 1;
        cu[m] = 1;
        for (idx_t k = 1; k < m; ++k) {
            bool cond = false;
            if ((k & 1U) == 0 && k <= M) cond = true;
            else if (((m - k) & 1U) == 0 && (m - k) <= M) cond = true;
            if (cond)
                cu[k] = p1[k - 1] + p1[k];
            else
                cu[k] = p1[k - 1] + p2[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    seq_t res = p1[n - 1];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
