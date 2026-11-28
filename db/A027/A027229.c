/*
 * A027229  a(n) = sum of squares of numbers in row n of array T given by
 *          A026747.
 * https://oeis.org/A027229
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)^2, where T is A026747:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k) =
 *            T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k<=n/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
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
    seq_t sum = 0;

    for (idx_t r = 0; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (idx_t k = 1; k + 1 <= r; ++k) {
            if ((r & 1) == 0 && k <= r / 2)
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p1[k];
        }
        if (r == n) {
            for (idx_t k = 0; k <= n; ++k)
                sum += cur[k] * cur[k];
        }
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
