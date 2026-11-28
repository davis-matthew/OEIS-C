/*
 * A026935  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A008288.
 * https://oeis.org/A026935
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), T(n,k) = D(k,n-k)
 *            (Delannoy, A008288 as triangle); rows via T(n,k) = T(n-1,k) +
 *            T(n-1,k-1) + T(n-2,k-1), T(n,0)=T(n,n)=1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 499 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    p2[0] = 1;                 /* row 0 */
    p1[0] = 1; p1[1] = 1;      /* row 1 */
    if (N == 0) { p1[0] = 1; }
    for (size_t r = 2; r <= N; ++r)
    {
        cur[0] = 1;
        cur[r] = 1;
        for (size_t k = 1; k < r; ++k)
            cur[k] = p1[k - 1] + p1[k] + p2[k - 1];
        seq_t *t = p2; p2 = p1; p1 = cur; cur = t;
    }
    seq_t *row = (N >= 1) ? p1 : p2;
    seq_t sum = 0;
    for (size_t k = 0; k + 2 <= N; ++k)
        sum += row[k] * row[k + 2];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return sum;
}
