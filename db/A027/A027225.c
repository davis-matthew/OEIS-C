/*
 * A027225  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026747.
 * https://oeis.org/A027225
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), with T = A026747:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k) =
 *            T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k<=n/2, else
 *            T(n-1,k-1)+T(n-1,k). Rows built iteratively
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t sz = (size_t)n + 1;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;
    for (idx_t r = 2; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (idx_t k = 1; k + 1 <= r; ++k) {
            if ((r & 1) == 0 && k <= r / 2)
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p1[k];
        }
        if (r == n) break;
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t s = 0;
    for (idx_t k = 0; k + 2 <= n; ++k)
        s += cur[k] * cur[k + 2];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
