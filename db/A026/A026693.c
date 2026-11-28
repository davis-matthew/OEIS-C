/*
 * A026693  T(2n,n), T given by A026692.
 * https://oeis.org/A026693
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n), T = A026692 with T(m,0)=T(m,m)=1; for m>=2,
 *            1<=k<=m-1: T(m,k)=T(m-1,k-1)+T(m-1,k) (+T(m-2,k-1) if k or m-k
 *            is 2h with 1<=h<=floor(m/4))
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t R = 2U * N;
    if (N == 0U)
        return (seq_t)1;

    seq_t *p2 = mem_new(seq_t, R + 2U);
    seq_t *p1 = mem_new(seq_t, R + 2U);
    seq_t *cu = mem_new(seq_t, R + 2U);

    p2[0] = (seq_t)1;                 /* row 0 */
    p1[0] = (seq_t)1;                 /* row 1 */
    p1[1] = (seq_t)1;

    for (size_t m = 2U; m <= R; ++m) {
        size_t limit = m / 4U;
        cu[0] = (seq_t)1;
        cu[m] = (seq_t)1;
        for (size_t k = 1U; k < m; ++k) {
            seq_t v = p1[k - 1U] + p1[k];
            bool inc = false;
            if ((k & 1U) == 0U && k / 2U >= 1U && k / 2U <= limit)
                inc = true;
            size_t d = m - k;
            if ((d & 1U) == 0U && d / 2U >= 1U && d / 2U <= limit)
                inc = true;
            if (inc)
                v = v + p2[k - 1U];
            cu[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }

    seq_t res = p1[N];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
