/*
 * A026869  a(n) = T(n,m) + T(n,m+1) + ... + T(n,n), m=[ (n+1)/2 ], T given by
 *          A026747.
 * https://oeis.org/A026869
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=m..n} T(n,k), m = floor((n+1)/2), T = A026747
 *            (T(n,0)=T(n,n)=1; for n>=2, 1<=k<=n-1: T(n,k) =
 *            T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k<=n/2, else
 *            T(n-1,k-1)+T(n-1,k))
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    seq_t *tmp;
    idx_t r, k;

    p2[0] = 1;                /* row 0 */
    p1[0] = 1; p1[1] = 1;     /* row 1 */
    seq_t *res = (n == 0) ? p2 : p1;

    for (r = 2; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (k = 1; k + 1 <= r; ++k) {
            if ((r & 1) == 0 && k <= r / 2)
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p1[k];
        }
        tmp = p2; p2 = p1; p1 = cur; cur = tmp;
        res = p1;
    }

    seq_t s = 0;
    for (k = (n + 1) / 2; k <= n; ++k)
        s += res[k];

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
