/*
 * A026336  a(n) = T(n,[ n/2 ]), where T is the array in A026323.
 * https://oeis.org/A026336
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), where T(0,0) = 1, T(r,k) = 0 for k >
 *            r+2 or k < 0 (with T(1,3) = 0), T(r,0) = 1, and for r >= 1, 1 <=
 *            k <= r+2: T(r,k) = T(r-1,k-2) + T(r-1,k-1) + T(r-1,k). Rows are
 *            truncated at k = r+2
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 27, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)(n / 2);
    size_t rows = (size_t)n;
    seq_t *cur = mem_new(seq_t, m + 1);
    cur[0] = 1;
    for (size_t r = 1; r <= rows; ++r) {
        size_t top = r + 2;
        if (top > m) top = m;
        for (size_t k = top; k >= 2; --k)
            cur[k] = cur[k] + cur[k - 1] + cur[k - 2];
        if (top >= 1)
            cur[1] = cur[1] + cur[0];
    }
    seq_t res = cur[m];
    mem_free(cur);
    return res;
}
