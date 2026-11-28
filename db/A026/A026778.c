/*
 * A026778  a(n) = Sum_{i=0..n} Sum_{j=0..n} T(i,j), T given by A026769.
 * https://oeis.org/A026778
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), T = A026769:
 *            T(i,0)=T(i,i)=1; for 1<=k<=i-1, T(i,k) = T(i-1,k-1) + T(i-2,k-1)
 *            + T(i-1,k) if k<=(i-1)/2, else T(i-1,k-1) + T(i-1,k); T(2,1)=2
 *            (the rule also gives this)
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 26, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *p2 = mem_new(seq_t, (size_t)n + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)n + 2);
    seq_t *cur = mem_new(seq_t, (size_t)n + 2);
    seq_t total = 0;

    for (idx_t r = 0; r <= n; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (idx_t c = 1; c < r; ++c) {
            if (c <= (r - 1) / 2)
                cur[c] = p1[c - 1] + p2[c - 1] + p1[c];
            else
                cur[c] = p1[c - 1] + p1[c];
        }
        for (idx_t c = 0; c <= r; ++c)
            total += cur[c];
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
