/*
 * A027224  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+1), with T given by A026747.
 * https://oeis.org/A027224
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+1), T = A026747
 *            (T(n,0)=T(n,n)=1; for even n and 1<=k<=n/2,
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k); otherwise
 *            T(n,k)=T(n-1,k-1)+T(n-1,k))
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cu = mem_new(seq_t, N + 2);
    seq_t res = 0;

    p2[0] = 1;            /* row 0 */
    p1[0] = 1; p1[1] = 1; /* row 1 */
    for (size_t r = 2; r <= N; ++r) {
        cu[0] = 1;
        cu[r] = 1;
        for (size_t k = 1; k + 1 <= r; ++k) {
            if ((r & 1) == 0 && k <= r / 2)
                cu[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cu[k] = p1[k - 1] + p1[k];
        }
        seq_t *t = p2; p2 = p1; p1 = cu; cu = t;
    }
    /* p1 now holds row N (N>=1) */
    for (size_t k = 0; k + 1 <= N; ++k)
        res += p1[k] * p1[k + 1];

    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
