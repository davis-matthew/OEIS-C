/*
 * A027322  Self-convolution of row n of array T given by A026120.
 * https://oeis.org/A027322
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+1} T(n,k)*T(n,n+1-k), with T the triangle
 *            A026120 (row n has n+2 entries; T(n,0)=1, T(n,1)=n-1,
 *            T(n,j)=T(n-1,j-2)+T(n-1,j-1)+T(n-1,j),
 *            T(n,n+1)=T(n-1,n-1)+T(n-1,n)); rows 1 and 2 start as 1,1,0 and
 *            1,1,2,1; a(0)=1, a(1)=2 as special cases
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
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
    /* row 1 = 1,1,0 */
    seq_t *prev = mem_new(seq_t, N + 3);
    seq_t *cur  = mem_new(seq_t, N + 3);
    prev[0] = (seq_t)1; prev[1] = (seq_t)1; prev[2] = (seq_t)0;

    for (size_t i = 2; i <= N; ++i) {
        cur[0] = (seq_t)1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j) {
            cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        cur[i + 1] = prev[i - 1] + prev[i];
        seq_t *t = prev; prev = cur; cur = t;
    }

    /* prev now holds row N, length N+2 */
    seq_t sum = (seq_t)0;
    for (size_t k = 0; k <= N + 1; ++k) {
        sum += prev[k] * prev[N + 1 - k];
    }

    mem_free(prev);
    mem_free(cur);
    return sum;
}
