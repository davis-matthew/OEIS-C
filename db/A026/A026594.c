/*
 * A026594  a(n) = T(2*n-1, n-2), where T is given by A026584.
 * https://oeis.org/A026594
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2*n-1, n-2), T = A026584 triangle: T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor(i/2), T(i,j)=T(i-1,j-2)+T(i-1,j) if i+j
 *            even, else T(i-1,j-2)+T(i-1,j-1)+T(i-1,j); rows computed up to
 *            column n-2 only
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 17, u64 n <= 31, u128 n <= 61,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2U) return (seq_t)0;
    idx_t I = 2U * n - 1U;
    idx_t J = n - 2U;
    seq_t *prev = mem_new(seq_t, J + 1U);
    seq_t *cur = mem_new(seq_t, J + 1U);
    prev[0] = (seq_t)1;
    for (idx_t i = 1U; i <= I; ++i) {
        for (idx_t j = 0U; j <= J; ++j) {
            seq_t v;
            if (j > 2U * i) v = (seq_t)0;
            else if (j == 0U || j == 2U * i) v = (seq_t)1;
            else if (j == 1U || j == 2U * i - 1U) v = (seq_t)(i / 2U);
            else if (((i + j) & 1U) == 0U) v = prev[j - 2U] + prev[j];
            else v = prev[j - 2U] + prev[j - 1U] + prev[j];
            cur[j] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[J];
    mem_free(prev);
    mem_free(cur);
    return res;
}
