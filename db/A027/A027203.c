/*
 * A027203  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026714.
 * https://oeis.org/A027203
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), T = A026714
 *            (T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k),
 *            plus T(n-2,k-1) if k in {floor((n-1)/2), floor(n/2),
 *            floor((n+2)/2)})
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 3);
    seq_t *p1 = mem_new(seq_t, N + 3);
    seq_t *c  = mem_new(seq_t, N + 3);
    seq_t res = 0;

    p2[0] = 1;            /* row 0 */
    p1[0] = 1; p1[1] = 1; /* row 1 */

    for (size_t i = 2; i <= N; ++i) {
        size_t h1 = (i - 1) / 2, h2 = i / 2, h3 = (i + 2) / 2;
        c[0] = 1;
        c[i] = 1;
        for (size_t j = 1; j < i; ++j) {
            seq_t v = p1[j - 1] + p1[j];
            if (j == h1 || j == h2 || j == h3) v += p2[j - 1];
            c[j] = v;
        }
        seq_t *t = p2; p2 = p1; p1 = c; c = t;
    }

    for (size_t k = 0; k + 2 <= N; ++k)
        res += p1[k] * p1[k + 2];

    mem_free(p2);
    mem_free(p1);
    mem_free(c);
    return res;
}
