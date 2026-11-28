/*
 * A026128  a(n) = T(2n,n), where T is the array in A026120.
 * https://oeis.org/A026128
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n), T = A026120 with column index j (T(i,0)=1;
 *            T(0,1)=0; T(1,1)=1; T(1,2)=0; for i>=2: T(i,1)=i-1,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) for 2<=j<=i,
 *            T(i,i+1)=T(i-1,i-1)+T(i-1,i))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    size_t target = (size_t)(2 * n);
    size_t width = target + 3;
    seq_t *prev = mem_new(seq_t, width);
    seq_t *cur = mem_new(seq_t, width);
    if (!prev || !cur)
        abort();

    /* row 1 = [1,1,0] */
    prev[0] = (seq_t)1;
    prev[1] = (seq_t)1;
    prev[2] = (seq_t)0;

    for (size_t i = 2; i <= target; ++i) {
        cur[0] = (seq_t)1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j)
            cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        cur[i + 1] = prev[i - 1] + prev[i];
        seq_t *t = prev;
        prev = cur;
        cur = t;
    }

    seq_t res = prev[(size_t)n];
    mem_free(prev);
    mem_free(cur);
    return res;
}
