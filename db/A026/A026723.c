/*
 * A026723  a(n) = Sum{T(i,j)}, 0<=i<=n, 0<=j<=i, T given by A026714.
 * https://oeis.org/A026723
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), with T from A026714:
 *            T(i,0)=T(i,i)=1; for 1<=j<=i-1, T(i,j)=T(i-1,j-1)+T(i-1,j), plus
 *            T(i-2,j-1) when j is (i-1)/2, i/2 or (i+2)/2 (integer division)
 * Range:     u8 n <= 5, u16 n <= 12, u32 n <= 25, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, N);
    seq_t *p1 = mem_new(seq_t, N);
    seq_t *cur = mem_new(seq_t, N);
    seq_t sum = 1;
    p1[0] = 1;
    for (size_t i = 1; i <= (size_t)n; ++i) {
        cur[0] = 1;
        cur[i] = 1;
        size_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        for (size_t j = 1; j < i; ++j) {
            seq_t v = p1[j - 1] + p1[j];
            if (j == h1 || j == h2 || j == h3) v += p2[j - 1];
            cur[j] = v;
        }
        for (size_t j = 0; j <= i; ++j) sum += cur[j];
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
