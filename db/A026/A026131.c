/*
 * A026131  a(n) = T(2n,n-2), where T is the array in A026120.
 * https://oeis.org/A026131
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-2), T = A026120 in shifted column index j'=j+1:
 *            T(i,0)=1, T(i,1)=i-1, T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) for
 *            2<=j<=i+1 (entries beyond row length are 0); row 1 = 1,1,0;
 *            a(n)=T(2n, n-1)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 3;
    size_t jmax = (size_t)n + 1;
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    prev[0] = 1; prev[1] = 1; prev[2] = 0;
    size_t rows = 2 * (size_t)n;
    for (size_t i = 2; i <= rows; ++i) {
        size_t lim = i + 1 < jmax ? i + 1 : jmax;
        cur[0] = 1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= lim; ++j) {
            cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[n - 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
