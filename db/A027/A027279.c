/*
 * A027279  a(n) = Sum_{k=0..2n-2} T(n,k) * T(n,k+2), with T given by A026568.
 * https://oeis.org/A027279
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-2} T(n,k)*T(n,k+2), where T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor((i+1)/2), and for 2<=j<=2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j)+[i+j even]*T(i-1,j-1) (A026568)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 13, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t maxlen = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *cur = mem_new(seq_t, maxlen);
    if (!prev || !cur) {
        if (prev) mem_free(prev);
        if (cur) mem_free(cur);
        return 0;
    }
    prev[0] = 1; /* row 0 */
    for (idx_t i = 1; i <= n; ++i) {
        idx_t len = 2 * i + 1;
        cur[0] = 1;
        cur[len - 1] = 1;
        cur[1] = (seq_t)((i + 1) / 2);
        cur[len - 2] = (seq_t)((i + 1) / 2);
        if (i >= 2) {
            for (idx_t j = 2; j + 3 <= len; ++j) {
                seq_t v = prev[j - 2] + prev[j];
                if (((i + j) & 1u) == 0) v += prev[j - 1];
                cur[j] = v;
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    /* prev now holds row n */
    seq_t s = 0;
    for (idx_t k = 0; k + 2 <= 2 * n - 0 && k <= 2 * n - 2; ++k) {
        s += prev[k] * prev[k + 2];
    }
    mem_free(prev);
    mem_free(cur);
    return s;
}
