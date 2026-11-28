/*
 * A026867  T(2n+1,n+3), T given by A026747.
 * https://oeis.org/A026867
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n+1, n+3), where T is A026747: T(n,0)=T(n,n)=1; for
 *            n>=2, 1<=k<=n-1: T(n,k) = T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n
 *            even and k<=n/2, else T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t R = (size_t)(2 * n + 1);
    size_t C = (size_t)(n + 3);
    seq_t *p2 = mem_new(seq_t, R + 2);
    seq_t *p1 = mem_new(seq_t, R + 2);
    seq_t *cur = mem_new(seq_t, R + 2);
    for (size_t r = 0; r <= R; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        if (r >= 2) {
            bool even = (r & 1) == 0;
            for (size_t k = 1; k < r; ++k) {
                if (even && k <= r / 2)
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
                else
                    cur[k] = p1[k - 1] + p1[k];
            }
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t res = p1[C];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
