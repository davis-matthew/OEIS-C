/*
 * A027283  a(n) = Sum_{k=0..2*n-1} T(n,k) * T(n,k+1), with T given by
 *          A026584.
 * https://oeis.org/A027283
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-1} T(n,k)*T(n,k+1), T = A026584 rows
 *            computed by the triangle recurrence (T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor(i/2), interior: T(i-1,j-2)+T(i-1,j)
 *            [+T(i-1,j-1) if i+j odd])
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 48,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t len = (size_t)(2 * n + 3);
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    prev[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        size_t cl = (size_t)(2 * i + 1);
        cur[0] = (seq_t)1;
        cur[cl - 1] = (seq_t)1;
        seq_t half = (seq_t)(i / 2);
        cur[1] = half;
        cur[cl - 2] = half;
        for (size_t k = 2; k + 2 <= cl - 1; ++k) {
            if (((i + k) & 1) == 0)
                cur[k] = prev[k - 2] + prev[k];
            else
                cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = (seq_t)0;
    size_t cl = (size_t)(2 * n + 1);
    for (size_t k = 0; k + 1 < cl; ++k)
        s += prev[k] * prev[k + 1];
    mem_free(prev);
    mem_free(cur);
    return s;
}
