/*
 * A027204  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A026714.
 * https://oeis.org/A027204
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), T = A026714:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k), plus
 *            T(n-2,k-1) if k=floor((n-1)/2), floor(n/2) or floor((n+2)/2)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    seq_t *tmp;
    idx_t i, j;
    seq_t s = 0;

    p2[0] = 1;                 /* row 0 */
    p1[0] = 1; p1[1] = 1;      /* row 1 */
    for (i = 2; i <= n; i++) {
        idx_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        cur[0] = 1;
        cur[i] = 1;
        for (j = 1; j < i; j++) {
            seq_t v = p1[j - 1] + p1[j];
            if (j == h1 || j == h2 || j == h3) v += p2[j - 1];
            cur[j] = v;
        }
        tmp = p2; p2 = p1; p1 = cur; cur = tmp;
    }
    for (j = 0; j + 3 <= n; j++) {
        s += p1[j] * p1[j + 3];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
