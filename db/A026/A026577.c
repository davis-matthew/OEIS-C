/*
 * A026577  T(2n-1,n-1), T given by A026568.
 * https://oeis.org/A026577
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n-1), T = A026568: T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor((i+1)/2), interior
 *            T(i,j)=T(i-1,j-2)+T(i-1,j)+[i+j even]*T(i-1,j-1). Computed by
 *            row DP restricted to columns 0..n-1
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 18, u128 n <= 18,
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
    size_t w = (size_t)n;
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    prev[0] = 1;
    idx_t last = 2 * n - 1;
    for (idx_t i = 1; i <= last; ++i) {
        for (idx_t j = 0; j < n; ++j) {
            seq_t v;
            if (j > 2 * i) {
                v = 0;
            } else if (j == 0 || j == 2 * i) {
                v = 1;
            } else if (j == 1 || j == 2 * i - 1) {
                v = (seq_t)((i + 1) / 2);
            } else {
                v = prev[j - 2] + prev[j];
                if (((i + j) & 1u) == 0) v = v + prev[j - 1];
            }
            cur[j] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[n - 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
