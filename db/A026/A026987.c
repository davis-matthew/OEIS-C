/*
 * A026987  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+1), with T given by A026681.
 * https://oeis.org/A026987
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+1), T = A026681
 *            (T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k) if k
 *            or n-k is 2h with 1<=h<=floor(n/4), else
 *            T(n-1,k-1)+T(n-2,k-1)+T(n-1,k))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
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
    seq_t *p2 = mem_new(seq_t, n + 3);
    seq_t *p1 = mem_new(seq_t, n + 3);
    seq_t *cur = mem_new(seq_t, n + 3);
    p2[0] = 1;            /* row 0 */
    p1[0] = 1; p1[1] = 1; /* row 1 */
    for (idx_t r = 2; r <= n; r++) {
        idx_t M = 2 * (r / 4);
        cur[0] = 1;
        cur[r] = 1;
        for (idx_t k = 1; k < r; k++) {
            idx_t m = r - k;
            bool cond = (((k & 1U) == 0) && k <= M) || (((m & 1U) == 0) && m <= M);
            if (cond)
                cur[k] = p1[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t s = 0;
    for (idx_t k = 0; k < n; k++)
        s += p1[k] * p1[k + 1];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
