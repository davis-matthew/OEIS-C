/*
 * A026111  a(n) = T(2n-1,n), where T is the array defined in A026105.
 * https://oeis.org/A026111
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n), T(i,0)=1; T(2,j)=1 for j=0..2; for i>=3,
 *            1<=j<=i: T(i,j) = T(i-1,j-2) + T(i-1,j-1) + T(i-1,j) (missing
 *            indices 0)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)1;
    idx_t w = n + 1;
    seq_t *row = mem_new(seq_t, w + 1);
    if (!row) return 0;
    row[0] = 1; row[1] = 1; row[2] = 1;
    idx_t last = 2 * n - 1;
    for (idx_t i = 3; i <= last; ++i) {
        idx_t top = (i < n) ? i : n;
        for (idx_t j = top; j >= 1; --j) {
            seq_t s = row[j - 1] + row[j];
            if (j >= 2) s += row[j - 2];
            row[j] = s;
        }
    }
    seq_t r = row[n];
    mem_free(row);
    return r;
}
