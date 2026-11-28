/*
 * A193002  Triangle T(n,k)=0 (k odd), T(0,0)=-3, T(n,0)=1 (n > 0) and T(n,k)
 *          = T(n-1,k) - T(n-2,k-2).
 * https://oeis.org/A193002
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, tabl
 * Formula:   T(n,k)=0 for k odd; T(0,0)=-3; T(n,0)=1 for n>0;
 *            T(n,k)=T(n-1,k)-T(n-2,k-2). Triangle read by rows
 * Range:     i8 n <= 68, i16 n <= 68, i32 n <= 68, i64 n <= 68, i128 n <= 68,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 68 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    if (k & 1) return (seq_t)0;
    idx_t j = k / 2;
    size_t len = (size_t)r + 1;
    seq_t *old = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    size_t m;
    old[0] = (seq_t)-3;
    for (m = 1; m < len; m++) old[m] = (seq_t)1;
    for (idx_t jj = 1; jj <= j; jj++) {
        for (m = 0; m < len; m++) {
            if (m < 2 * (size_t)jj) cur[m] = (seq_t)0;
            else cur[m] = cur[m - 1] - old[m - 2];
        }
        seq_t *t = old; old = cur; cur = t;
    }
    seq_t res = old[r];
    mem_free(old);
    mem_free(cur);
    return res;
}
