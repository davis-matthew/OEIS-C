/*
 * A026595  a(n) = T(n, floor(n/2)), where T is given by A026584.
 * https://oeis.org/A026595
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026584(n, floor(n/2)), where T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor(i/2) (i>=1), and for 2<=j<=2i-2:
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) if i+j odd, else
 *            T(i-1,j-2)+T(i-1,j)
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 32, u64 n <= 61, u128 n <= 119,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    idx_t w = 2 * n + 2;
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    prev[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t len = 2 * i + 1;
        cur[0] = (seq_t)1;
        cur[len - 1] = (seq_t)1;
        seq_t half = (seq_t)(i / 2);
        cur[1] = half;
        cur[len - 2] = half;
        for (idx_t k = 2; k + 2 <= len - 1 && k <= 2 * i - 2; ++k) {
            if (((i + k) & 1) == 0)
                cur[k] = prev[k - 2] + prev[k];
            else
                cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[n / 2];
    mem_free(prev);
    mem_free(cur);
    return res;
}
