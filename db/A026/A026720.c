/*
 * A026720  T(n,[ n/2 ]), T given by A026714.
 * https://oeis.org/A026720
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), where T is A026714 (rows from n=0):
 *            T(n,0)=T(n,n)=1; for n>=2, 1<=k<=n-1: T(n,k)=T(n-1,k-1)+T(n-1,k)
 *            (+T(n-2,k-1) if k in {floor((n-1)/2), floor(n/2),
 *            floor((n+2)/2)}); T(0,0)=1, T(1,0)=T(1,1)=1
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 27, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)1;
    size_t w = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    p2[0] = (seq_t)1;
    p1[0] = (seq_t)1;
    p1[1] = (seq_t)1;
    for (idx_t i = 2; i <= n; ++i) {
        cur[0] = (seq_t)1;
        cur[i] = (seq_t)1;
        idx_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        for (idx_t j = 1; j < i; ++j) {
            seq_t v = p1[j - 1] + p1[j];
            if (j == h1 || j == h2 || j == h3) v += p2[j - 1];
            cur[j] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t r = p1[n / 2];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return r;
}
