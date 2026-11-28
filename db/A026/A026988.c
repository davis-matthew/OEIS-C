/*
 * A026988  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026681.
 * https://oeis.org/A026988
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), T = A026681:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k) if k
 *            or n-k is 2h with 1<=h<=floor(n/4), else
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t w = (size_t)n + 1;
    seq_t *buf = mem_new(seq_t, 3 * w);
    buf[0] = 1;                    /* row 0 */
    buf[w] = 1; buf[w + 1] = 1;    /* row 1 */
    for (idx_t r = 2; r <= n; r++) {
        seq_t *cur = buf + (size_t)(r % 3) * w;
        seq_t *p1 = buf + (size_t)((r - 1) % 3) * w;
        seq_t *p2 = buf + (size_t)((r - 2) % 3) * w;
        idx_t M = 2 * (r / 4);
        cur[0] = 1;
        cur[r] = 1;
        for (idx_t k = 1; k < r; k++) {
            idx_t m = r - k;
            bool cond = ((k % 2 == 0) && k <= M) || ((m % 2 == 0) && m <= M);
            if (cond)
                cur[k] = p1[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
        }
    }
    seq_t *row = buf + (size_t)(n % 3) * w;
    seq_t s = 0;
    for (idx_t k = 0; k + 2 <= n; k++)
        s += row[k] * row[k + 2];
    mem_free(buf);
    return s;
}
