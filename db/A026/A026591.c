/*
 * A026591  a(n) = T(2*n, n-1), where T is given by A026584.
 * https://oeis.org/A026591
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2*n, n-1), where T = A026584 (irregular triangle):
 *            T(i,0)=T(i,2i)=1; T(i,1)=T(i,2i-1)=floor(i/2); for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j) if i+j even, else
 *            T(i-1,j-2)+T(i-1,j-1)+T(i-1,j). Rows are computed iteratively up
 *            to row 2n
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 31, u128 n <= 60,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1U) return (seq_t)0;

    idx_t target = 2U * n;
    idx_t j = n - 1U;
    idx_t width = 2U * target + 2U;

    seq_t *prev = mem_new(seq_t, width);
    seq_t *cur = mem_new(seq_t, width);

    prev[0] = (seq_t)1;

    for (idx_t i = 1U; i <= target; ++i)
    {
        idx_t len = 2U * i + 1U;
        cur[0] = (seq_t)1;
        cur[len - 1U] = (seq_t)1;
        seq_t half = (seq_t)(i / 2U);
        cur[1] = half;
        cur[len - 2U] = half;

        for (idx_t k = 2U; k + 2U <= len - 1U; ++k)
        {
            if (((i + k) & 1U) == 0U)
                cur[k] = prev[k - 2U] + prev[k];
            else
                cur[k] = prev[k - 2U] + prev[k - 1U] + prev[k];
        }

        seq_t *t = prev;
        prev = cur;
        cur = t;
    }

    seq_t result = prev[j];
    mem_free(prev);
    mem_free(cur);
    return result;
}
