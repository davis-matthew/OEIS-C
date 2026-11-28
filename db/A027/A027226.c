/*
 * A027226  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A026747.
 * https://oeis.org/A027226
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), T = A026747 triangle:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1,
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k<=n/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *p2 = mem_new(seq_t, (size_t)n + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)n + 2);
    seq_t *cur = mem_new(seq_t, (size_t)n + 2);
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
        if (r < n) {
            seq_t *t = p2;
            p2 = p1;
            p1 = cur;
            cur = t;
        }
    }
    seq_t s = 0;
    for (idx_t k = 0; k + 3 <= n; ++k)
        s += cur[k] * cur[k + 3];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
