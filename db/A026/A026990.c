/*
 * A026990  a(n) = Sum_{k=0..n} (k+1) * A026681(n, k).
 * https://oeis.org/A026990
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,k), T = A026681 triangle:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k) if k
 *            or n-k is even and <= 2*floor(n/4), else
 *            T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 24, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    seq_t result;

    p1[0] = 1; /* row 0 */
    for (size_t m = 1; m <= N; ++m) {
        size_t M = 2 * (m / 4);
        cur[0] = 1;
        cur[m] = 1;
        for (size_t k = 1; k + 1 <= m; ++k) {
            bool cond = false;
            if (((k & 1U) == 0) && k <= M)
                cond = true;
            else if ((((m - k) & 1U) == 0) && (m - k) <= M)
                cond = true;
            if (cond || m < 2)
                cur[k] = p1[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    /* p1 holds row N */
    result = 0;
    for (size_t k = 0; k <= N; ++k)
        result += (seq_t)(k + 1) * p1[k];

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
