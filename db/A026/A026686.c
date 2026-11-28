/*
 * A026686  T(2n-1,n-2), T given by A026681.
 * https://oeis.org/A026686
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n-2), T = A026681: T(n,0)=T(n,n)=1; for 1<=k<=n-1,
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) if k or n-k is 2h with
 *            1<=h<=floor(n/4), else T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A026686_row(size_t N, size_t col)
{
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    p2[0] = 1;            /* row 0 */
    p1[0] = 1; p1[1] = 1; /* row 1 */
    for (size_t r = 2; r <= N; ++r) {
        size_t M = 2 * (r / 4);
        cur[0] = 1;
        cur[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            bool cond = false;
            if ((k & 1U) == 0 && k <= M) cond = true;
            else if (((r - k) & 1U) == 0 && (r - k) <= M) cond = true;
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
    seq_t res = p1[col];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}

seq_t a(idx_t n)
{
    size_t nn = (size_t)n;
    return A026686_row(2 * nn - 1, nn - 2);
}
