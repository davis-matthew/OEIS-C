/*
 * A026690  a(n) = Sum{T(i,j)}, 0<=i<=n, 0<=j<=n, T given by A026681.
 * https://oeis.org/A026690
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), T from A026681:
 *            T(i,0)=T(i,i)=1; for 1<=j<=i-1, T(i,j)=T(i-1,j-1)+T(i-1,j) if j
 *            or i-j is 2h with 1<=h<=floor(i/4), else
 *            T(i,j)=T(i-1,j-1)+T(i-2,j-1)+T(i-1,j)
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 27, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t sz = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    seq_t total = 0;

    for (idx_t i = 0; i <= n; ++i) {
        idx_t M = 2 * (i / 4);
        cur[0] = 1;
        cur[i] = 1;
        if (i >= 2) {
            for (idx_t k = 1; k < i; ++k) {
                bool cond = false;
                if ((k & 1U) == 0 && k <= M)
                    cond = true;
                else if (((i - k) & 1U) == 0 && (i - k) <= M)
                    cond = true;
                if (cond)
                    cur[k] = p1[k - 1] + p1[k];
                else
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            }
        }
        for (idx_t k = 0; k <= i; ++k)
            total += cur[k];
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return total;
}
