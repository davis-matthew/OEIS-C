/*
 * A026757  a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), T given by A026747.
 * https://oeis.org/A026757
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n-k,k), T = A026747
 *            (T(r,0)=T(r,r)=1; for even r and 1<=k<=r/2,
 *            T(r,k)=T(r-1,k-1)+T(r-2,k-1)+T(r-1,k), else
 *            T(r,k)=T(r-1,k-1)+T(r-1,k))
 * Range:     u8 n <= 10, u16 n <= 20, u32 n <= 40, u64 n <= 80, u128 n <= 160,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    seq_t sum = 0;
    for (idx_t r = 0; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        if (r >= 2) {
            for (idx_t k = 1; k + 1 <= r; ++k) {
                if ((r & 1) == 0 && k <= r / 2)
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
                else
                    cur[k] = p1[k - 1] + p1[k];
            }
        }
        idx_t k = n - r;
        if (k <= r) sum += cur[k];
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
