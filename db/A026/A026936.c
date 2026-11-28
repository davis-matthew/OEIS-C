/*
 * A026936  a(n) = Sum_{k=0..n-3} T(n,k) * T(n,k+3), with T given by A008288.
 * https://oeis.org/A026936
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-3} T(n,k)*T(n,k+3), T(n,k) = D(n-k,k)
 *            (A008288, Delannoy numbers by antidiagonals), via
 *            T(n,0)=T(n,n)=1, T(n,k)=T(n-1,k)+T(n-1,k-1)+T(n-2,k-1)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return 0;
    size_t len = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *c  = mem_new(seq_t, len);
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;
    for (idx_t m = 2; m <= n; ++m)
    {
        c[0] = 1;
        c[m] = 1;
        for (idx_t k = 1; k < m; ++k)
            c[k] = p1[k] + p1[k - 1] + p2[k - 1];
        seq_t *t = p2;
        p2 = p1;
        p1 = c;
        c = t;
    }
    /* p1 now holds row n */
    seq_t sum = 0;
    for (idx_t k = 0; k + 3 <= n; ++k)
        sum += p1[k] * p1[k + 3];
    mem_free(p2);
    mem_free(p1);
    mem_free(c);
    return sum;
}
