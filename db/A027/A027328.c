/*
 * A027328  a(n) is the sum of squares of the numbers in row n of array T
 *          given by A026120.
 * https://oeis.org/A027328
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+1} T(n,k)^2, where row n of A026120 is
 *            T(n,0)=1, T(n,1)=n-1, T(n,j)=T(n-1,j-2)+T(n-1,j-1)+T(n-1,j) for
 *            2<=j<=n, T(n,n+1)=T(n-1,n-1)+T(n-1,n); rows 0 = [1,0], 1 =
 *            [1,1,0] (n>=2 uses the recurrence)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)2;
    size_t N = (size_t)n;
    seq_t *p = mem_new(seq_t, N + 3);
    seq_t *c = mem_new(seq_t, N + 3);
    p[0] = 1; p[1] = 1; p[2] = 0;   /* row 1 */
    for (size_t i = 2; i <= N; ++i) {
        c[0] = 1;
        c[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j)
            c[j] = p[j - 2] + p[j - 1] + p[j];
        c[i + 1] = p[i - 1] + p[i];
        seq_t *t = p; p = c; c = t;
    }
    seq_t s = 0;
    for (size_t j = 0; j <= N + 1; ++j)
        s += p[j] * p[j];
    mem_free(p);
    mem_free(c);
    return s;
}
