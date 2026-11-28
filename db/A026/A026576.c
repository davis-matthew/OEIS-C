/*
 * A026576  T(2n,n-2), T given by A026568.
 * https://oeis.org/A026576
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-2), T = A026568: T(i,0)=T(i,2i)=1;
 *            T(i,1)=T(i,2i-1)=floor((i+1)/2); for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) if i+j even, else
 *            T(i-1,j-2)+T(i-1,j)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t w = (size_t)(n - 1);          /* columns 0..n-2 */
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    prev[0] = 1;
    for (idx_t i = 1; i <= 2 * n; ++i) {
        for (size_t j = 0; j < w; ++j) {
            idx_t jj = (idx_t)j;
            seq_t v;
            if (jj > 2 * i) v = 0;
            else if (jj == 0 || jj == 2 * i) v = 1;
            else if (jj == 1 || jj == 2 * i - 1) v = (seq_t)((i + 1) / 2);
            else {
                v = prev[j - 2] + prev[j];
                if (((i + jj) & 1u) == 0) v = v + prev[j - 1];
            }
            cur[j] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t r = prev[w - 1];
    mem_free(prev);
    mem_free(cur);
    return r;
}
