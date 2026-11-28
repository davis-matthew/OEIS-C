/*
 * A026776  a(n) = Sum_{k=0..n} T(n,k), T given by A026769.
 * https://oeis.org/A026776
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), T = A026769: T(n,0)=T(n,n)=1;
 *            T(2,1)=2; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 *            if k<=(n-1)/2, else T(n-1,k-1)+T(n-1,k). Row sums computed row
 *            by row
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 27, u64 n <= 52, u128 n <= 103,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    seq_t sum = 1;
    p1[0] = 1; /* row 0 */
    for (idx_t r = 1; r <= n; ++r) {
        sum = 0;
        for (idx_t c = 0; c <= r; ++c) {
            seq_t v;
            if (c == 0 || c == r) {
                v = 1;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                v = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                v = p1[c - 1] + p1[c];
            }
            cur[c] = v;
            sum += v;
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
