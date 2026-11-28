/*
 * A027284  a(n) = Sum_{k=0..2*n-2} T(n,k) * T(n,k+2), with T given by
 *          A026584.
 * https://oeis.org/A027284
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2*n-2} T(n,k)*T(n,k+2), T = A026584 rows
 *            computed by recurrence: T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor(i/2),
 *            T(i,j)=T(i-1,j-2)+T(i-1,j)(+T(i-1,j-1) if i+j odd)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 48,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2U) return (seq_t)0;
    size_t sz = (size_t)(2U * n + 3U);
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    prev[0] = (seq_t)1;
    for (idx_t i = 1U; i <= n; ++i) {
        idx_t len = 2U * i + 1U;
        cur[0] = (seq_t)1;
        cur[len - 1U] = (seq_t)1;
        seq_t half = (seq_t)(i / 2U);
        cur[1] = half;
        cur[len - 2U] = half;
        for (idx_t k = 2U; k + 3U <= len; ++k) {
            if (((i + k) & 1U) == 0U)
                cur[k] = prev[k - 2U] + prev[k];
            else
                cur[k] = prev[k - 2U] + prev[k - 1U] + prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t s = (seq_t)0;
    for (idx_t k = 0U; k + 2U <= 2U * n; ++k)
        s += prev[k] * prev[k + 2U];
    mem_free(prev);
    mem_free(cur);
    return s;
}
