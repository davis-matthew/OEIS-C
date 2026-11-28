/*
 * A026592  a(n) = T(2*n, n-2), where T is given by A026584.
 * https://oeis.org/A026592
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2*n, n-2), where T = A026584 (T(i,0)=T(i,2i)=1;
 *            T(i,1)=T(i,2i-1)=floor(i/2); for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j) if i+j even, else
 *            T(i-1,j-2)+T(i-1,j-1)+T(i-1,j)); computed by row DP, columns
 *            0..n-2 only
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 17, u64 n <= 31, u128 n <= 60,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t W = n - 1;              /* columns 0..n-2 */
    idx_t R = 2 * n;
    seq_t *prev = mem_new(seq_t, (size_t)W + 2);
    seq_t *cur = mem_new(seq_t, (size_t)W + 2);
    prev[0] = (seq_t)1;
    for (idx_t i = 1; i <= R; i++) {
        idx_t top = 2 * i;
        if (top > W - 1) top = W - 1;
        for (idx_t j = 0; j <= top; j++) {
            seq_t v;
            if (j == 2 * i) v = (seq_t)1;
            else if (j == 0) v = (seq_t)1;
            else if (j == 1 || j == 2 * i - 1) v = (seq_t)(i / 2);
            else {
                v = prev[j - 2] + prev[j];
                if (((i + j) & 1) == 1) v += prev[j - 1];
            }
            cur[j] = v;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[W - 1];
    mem_free(prev);
    mem_free(cur);
    return res;
}
