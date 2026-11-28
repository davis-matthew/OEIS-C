/*
 * A026303  a(n) = T(3n,n), where T is the array in A026300.
 * https://oeis.org/A026303
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(3n,n), where T(0,0) = 1, T(r,0) = 1, * T(r,k) =
 *            T(r-1,k-2) + T(r-1,k-1) + T(r-1,k) for 1 <= k <= r * (terms with
 *            k-2 < 0 or k > r-1 taken as 0), T(r,k) = 0 for k > r
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 11, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    seq_t *row = mem_new(seq_t, m + 1);
    row[0] = 1;
    size_t R = 3 * m;
    for (size_t r = 1; r <= R; ++r) {
        size_t top = r < m ? r : m;
        for (size_t k = top; k >= 1; --k) {
            seq_t s = row[k] + row[k - 1];
            if (k >= 2) s += row[k - 2];
            row[k] = s;
        }
    }
    seq_t res = row[m];
    mem_free(row);
    return res;
}
