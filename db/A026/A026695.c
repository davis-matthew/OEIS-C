/*
 * A026695  T(2n,n-2), T given by A026692.
 * https://oeis.org/A026695
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-2), with T from A026692: T(m,0)=T(m,m)=1; for
 *            1<=k<=m-1, T(m,k)=T(m-1,k-1)+T(m-1,k)+T(m-2,k-1) if k or m-k is
 *            even and in [2,2*floor(m/4)], else T(m-1,k-1)+T(m-1,k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2U)
        return (seq_t)0;
    size_t R = (size_t)(2U * n);
    size_t W = R + 1U;
    seq_t *t = mem_new(seq_t, W * W);
    if (!t)
        return (seq_t)0;
    for (size_t m = 0U; m <= R; ++m) {
        t[m * W + 0U] = (seq_t)1;
        t[m * W + m] = (seq_t)1;
        if (m >= 2U) {
            size_t lim = 2U * (m / 4U);
            for (size_t k = 1U; k < m; ++k) {
                seq_t v = t[(m - 1U) * W + (k - 1U)] + t[(m - 1U) * W + k];
                size_t j = m - k;
                bool inc = ((k & 1U) == 0U && k >= 2U && k <= lim) ||
                           ((j & 1U) == 0U && j >= 2U && j <= lim);
                if (inc)
                    v = v + t[(m - 2U) * W + (k - 1U)];
                t[m * W + k] = v;
            }
        }
    }
    seq_t res = t[R * W + (size_t)(n - 2U)];
    mem_free(t);
    return res;
}
