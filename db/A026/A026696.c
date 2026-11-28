/*
 * A026696  T(2n-1,n-1), T given by A026692.
 * https://oeis.org/A026696
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n-1), T = A026692: T(r,0)=T(r,r)=1; for r>=2,
 *            1<=k<=r-1: T(r,k)=T(r-1,k-1)+T(r-1,k)+T(r-2,k-1) if k or r-k is
 *            2h with 1<=h<=floor(r/4), else T(r-1,k-1)+T(r-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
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
    if (n < 1U)
        return (seq_t)0;

    size_t m = (size_t)(2U * n - 1U);   /* target row */
    size_t target = (size_t)(n - 1U);   /* target column */

    seq_t *p2 = mem_new(seq_t, m + 2U);
    seq_t *p1 = mem_new(seq_t, m + 2U);
    seq_t *cur = mem_new(seq_t, m + 2U);

    p1[0] = (seq_t)1;                   /* row 0 */
    for (size_t r = 1U; r <= m; ++r) {
        cur[0] = (seq_t)1;
        cur[r] = (seq_t)1;
        size_t limit = r / 4U;
        for (size_t k = 1U; k < r; ++k) {
            seq_t v = p1[k - 1U] + p1[k];
            bool inc = false;
            if ((k & 1U) == 0U && k / 2U <= limit)
                inc = true;
            size_t d = r - k;
            if ((d & 1U) == 0U && d / 2U <= limit)
                inc = true;
            if (inc)
                v = v + p2[k - 1U];
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    seq_t res = p1[target];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
