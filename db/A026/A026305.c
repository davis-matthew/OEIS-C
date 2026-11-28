/*
 * A026305  a(n) = T(2n,n-1), where T is the array in A026300.
 * https://oeis.org/A026305
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-1), T = Motzkin triangle A026300: T(0,0)=1,
 *            T(r,0)=1, T(r,k) = T(r-1,k-2) + T(r-1,k-1) + T(r-1,k) for k>=1
 *            (out-of-range entries are 0)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)(n - 1);
    size_t R = (size_t)(2 * n);
    seq_t *t = mem_new(seq_t, m + 1);
    t[0] = 1;
    for (size_t r = 1; r <= R; ++r) {
        size_t top = (r < m) ? r : m;
        for (size_t k = top; k >= 1; --k) {
            seq_t s = t[k] + t[k - 1];
            if (k >= 2) s += t[k - 2];
            t[k] = s;
        }
    }
    seq_t res = t[m];
    mem_free(t);
    return res;
}
