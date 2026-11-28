/*
 * A026715  T(2n,n), T given by A026714.
 * https://oeis.org/A026715
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n), T = A026714: T(m,0)=T(m,m)=1; for m>=2,
 *            1<=k<=m-1, T(m,k)=T(m-1,k-1)+T(m-1,k) (+T(m-2,k-1) if k in
 *            {floor((m-1)/2), floor(m/2), floor((m+2)/2)}); T(0,0)=1
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    size_t R = (size_t)(2 * n);
    size_t sz = R + 2;
    seq_t *p2 = mem_new(seq_t, sz);
    seq_t *p1 = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    /* row 0 in p2, row 1 in p1 */
    p2[0] = (seq_t)1;
    p1[0] = (seq_t)1;
    p1[1] = (seq_t)1;
    for (size_t i = 2; i <= R; ++i) {
        size_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        cur[0] = (seq_t)1;
        cur[i] = (seq_t)1;
        for (size_t j = 1; j < i; ++j) {
            seq_t v = p1[j - 1] + p1[j];
            if (j == h1 || j == h2 || j == h3) v += p2[j - 1];
            cur[j] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t res = p1[(size_t)n];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
