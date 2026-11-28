/*
 * A191492  Central coefficients of triangle A191490.
 * https://oeis.org/A191492
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A191490(2*n,n), where T(r,0)=1,
 *            T(r,k)=T(r-1,k)+(r-1)*T(r-1,k-1) for 1<=k<r,
 *            T(r,r)=(r-1)*T(r-1,r-1)+1, T(0,0)=1
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 7, u64 n <= 12, u128 n <= 21,
 *            big any n
 * Validated: full, pass, 46 terms through n = 45 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    idx_t R = 2 * n;
    seq_t *t = mem_new(seq_t, (size_t)n + 1);
    t[0] = (seq_t)1;
    for (idx_t r = 1; r <= R; ++r) {
        idx_t top = (r < n) ? r : n;
        for (idx_t k = top; k >= 1; --k) {
            if (k < r) {
                t[k] = t[k] + (seq_t)(r - 1) * t[k - 1];
            } else {
                t[k] = (seq_t)(r - 1) * t[k - 1] + (seq_t)1;
            }
        }
    }
    seq_t res = t[n];
    mem_free(t);
    return res;
}
