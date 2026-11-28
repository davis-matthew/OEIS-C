/*
 * A027213  Sum of squares of numbers in row n of array T given by A026725.
 * https://oeis.org/A027213
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)^2, where T is A026725:
 *            T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k), plus T(n-2,k-1) if
 *            n odd and k=(n-1)/2
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *p2 = mem_new(seq_t, (size_t)n + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)n + 2);
    seq_t *cur = mem_new(seq_t, (size_t)n + 2);
    for (idx_t r = 0; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (idx_t k = 1; k < r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if ((r & 1) && k == (r - 1) / 2)
                v += p2[k - 1];
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t s = 0;
    for (idx_t k = 0; k <= n; ++k)
        s += p1[k] * p1[k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
