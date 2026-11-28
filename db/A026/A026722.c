/*
 * A026722  a(n) = T(n,0) + T(n,1) + ... + T(n,[ n/2 ]), T given by A026714.
 * https://oeis.org/A026722
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n,k), T = A026714
 *            (T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k),
 *            plus T(n-2,k-1) if k is floor((n-1)/2), floor(n/2) or
 *            floor((n+2)/2)); a(0)=1, a(1)=1
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 27, u64 n <= 29, u128 n <= 29,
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
    size_t w = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    seq_t *tmp;
    size_t i, j;

    p1[0] = 1;              /* row 0 */
    if (n == 0) {
        seq_t r = p1[0];
        mem_free(p2); mem_free(p1); mem_free(cur);
        return r;
    }
    /* row 1 */
    p2[0] = 1; p2[1] = 1;
    /* now p2 = row 1, p1 = row 0; swap so p1 = row 1, p2 = row 0 */
    tmp = p1; p1 = p2; p2 = tmp;

    for (i = 2; i <= (size_t)n; ++i) {
        size_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        cur[0] = 1;
        cur[i] = 1;
        for (j = 1; j < i; ++j) {
            seq_t v = p1[j - 1] + p1[j];
            if (j == h1 || j == h2 || j == h3) v += p2[j - 1];
            cur[j] = v;
        }
        tmp = p2; p2 = p1; p1 = cur; cur = tmp;
    }

    seq_t s = 0;
    for (j = 0; j <= (size_t)n / 2; ++j) s += p1[j];
    mem_free(p2); mem_free(p1); mem_free(cur);
    return s;
}
