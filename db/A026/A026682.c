/*
 * A026682  a(n) = A026681(2n,n).
 * https://oeis.org/A026682
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026681(2n,n), where T(n,0)=T(n,n)=1 and, for 1<=k<=n-1,
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) if k or n-k is 2h with
 *            1<=h<=floor(n/4), else T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 29, u128 n <= 57,
 *            big any n
 * Validated: full, pass, 1457 terms through n = 1456 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return 1;
    size_t w = (size_t)n + 2;
    seq_t *r0 = mem_new(seq_t, w);
    seq_t *r1 = mem_new(seq_t, w);
    seq_t *r2 = mem_new(seq_t, w);
    seq_t *pp = r0, *p = r1, *c = r2;
    p[0] = 1;                       /* row 0 */
    /* row 1 */
    c[0] = 1;
    c[1] = 1;
    {
        seq_t *t = pp; pp = p; p = c; c = t;
    }
    idx_t last = 2 * n;
    for (idx_t m = 2; m <= last; m++) {
        idx_t M = 2 * (m / 4);
        idx_t kmax = (m - 1 < n) ? (m - 1) : n;
        c[0] = 1;
        for (idx_t k = 1; k <= kmax; k++) {
            bool cond = false;
            if ((k & 1U) == 0 && k <= M)
                cond = true;
            else {
                idx_t d = m - k;
                if ((d & 1U) == 0 && d <= M)
                    cond = true;
            }
            seq_t v = p[k - 1] + p[k];
            if (!cond)
                v += pp[k - 1];
            c[k] = v;
        }
        if (m <= n)
            c[m] = 1;
        seq_t *t = pp; pp = p; p = c; c = t;
    }
    seq_t res = p[n];
    mem_free(r0);
    mem_free(r1);
    mem_free(r2);
    return res;
}
