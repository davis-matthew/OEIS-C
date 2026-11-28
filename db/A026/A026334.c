/*
 * A026334  T(4n,n), where T is the array in A026323.
 * https://oeis.org/A026334
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(4n,n), where T(0,0) = 1, T(0,k) = 0 for k > 0, and for
 *            m >= 1 T(m,k) = T(m-1,k-2) + T(m-1,k-1) + T(m-1,k) for 0 <= k <=
 *            m+2 (out-of-range terms are 0), and T(m,k) = 0 for k > m+2 (the
 *            row is cut off at column m+2)
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 9, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 1;
    seq_t *cur = mem_new(seq_t, w);
    cur[0] = 1;
    size_t rows = 4 * (size_t)n;
    for (size_t m = 1; m <= rows; ++m) {
        size_t hi = w - 1;
        if (hi > m + 2) hi = m + 2;
        for (size_t k = hi; k >= 1; --k) {
            seq_t s = cur[k] + cur[k - 1];
            if (k >= 2) s += cur[k - 2];
            cur[k] = s;
        }
    }
    seq_t r = cur[w - 1];
    mem_free(cur);
    return r;
}
