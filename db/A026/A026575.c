/*
 * A026575  T(2n,n-1), T given by A026568.
 * https://oeis.org/A026575
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-1), T = A026568: T(i,0)=T(i,2i)=1;
 *            T(i,1)=T(i,2i-1)=floor((i+1)/2); for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j)+(i+j even ? T(i-1,j-1) : 0). Computed
 *            by row DP over columns 0..n-1 only
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 16, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t w = (size_t)n;              /* columns 0..n-1 */
    seq_t *prev = mem_new(seq_t, w + 2);
    seq_t *cur = mem_new(seq_t, w + 2);
    idx_t rows = 2 * n;
    prev[0] = 1;                       /* row 0 */
    for (idx_t i = 1; i <= rows; ++i) {
        seq_t half = (seq_t)((i + 1) / 2);
        for (size_t j = 0; j < w; ++j) {
            idx_t jj = (idx_t)j;
            seq_t v;
            if (jj > 2 * i) {
                v = 0;
            } else if (jj == 0 || jj == 2 * i) {
                v = 1;
            } else if (jj == 1 || jj == 2 * i - 1) {
                v = half;
            } else {
                v = prev[j - 2] + prev[j];
                if (((i + jj) & 1u) == 0) v = v + prev[j - 1];
            }
            cur[j] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[w - 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
