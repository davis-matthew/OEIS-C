/*
 * A220399  A convolution triangle of numbers obtained from A057682.
 * https://oeis.org/A220399
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = 3*T(n-1,k) + T(n-1,k-1) - 3*T(n-2,k) - T(n-2,k-1),
 *            T(0,0)=1, T(n,0)=0 for n>0, T(n,k)=0 if k>n; the sequence is the
 *            triangle read by rows
 * Range:     i8 n <= 39, i16 n <= 54, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t kk = n - r * (r + 1) / 2;

    size_t w = (size_t)r + 2;
    seq_t *p2 = mem_new(seq_t, w);
    seq_t *p1 = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    seq_t res = 0;

    /* row 0 stored in p1 */
    p1[0] = 1;
    if (r == 0) {
        res = p1[kk];
    } else {
        for (idx_t i = 1; i <= r; i++) {
            for (size_t k = 0; k < w; k++) cur[k] = 0;
            for (size_t k = 1; k <= (size_t)i; k++) {
                seq_t v = (seq_t)3 * p1[k] + p1[k - 1];
                if (i >= 2) v -= (seq_t)3 * p2[k] + p2[k - 1];
                cur[k] = v;
            }
            seq_t *t = p2;
            p2 = p1;
            p1 = cur;
            cur = t;
        }
        res = p1[kk];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
