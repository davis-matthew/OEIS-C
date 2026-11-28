/*
 * A027268  a(n) = Sum_{k=0..2n-1} T(n,k) * T(n,k+1), with T given by A026536.
 * https://oeis.org/A027268
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-1} T(n,k)*T(n,k+1), T = A026536 triangle:
 *            T(i,0)=T(i,2i)=1, T(i,1)=T(i,2i-1)=floor(i/2),
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) for even i,
 *            T(i-1,j-2)+T(i-1,j) for odd i, j=2..2i-2
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t len = 2 * n + 1;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    prev[0] = 1;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t top = 2 * i;
        cur[0] = 1;
        cur[top] = 1;
        seq_t half = (seq_t)(i / 2);
        cur[1] = half;
        cur[top - 1] = half;
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j + 2 <= top; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j + 2 <= top; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        seq_t *t = prev;
        prev = cur;
        cur = t;
    }
    seq_t sum = 0;
    for (idx_t k = 0; k < 2 * n; ++k)
        sum += prev[k] * prev[k + 1];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
