/*
 * A027314  a(n) is the sum of squares of numbers in row n of array T given by
 *          A026323.
 * https://oeis.org/A027314
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+2} T(n,k)^2, where T(0,0)=1, T(0,1)=T(0,2)=0,
 *            T(n,0)=1, T(n,1)=T(n-1,0)+T(n-1,1),
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) (A026323)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 11, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t len = N + 5;
    seq_t *row = mem_new(seq_t, len);
    row[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        /* update in place, descending k */
        for (size_t k = r + 2; k >= 2; --k)
            row[k] = row[k - 2] + row[k - 1] + row[k];
        row[1] = row[0] + row[1];
        row[0] = 1;
    }
    seq_t s = 0;
    for (size_t k = 0; k <= N + 2; ++k)
        s += row[k] * row[k];
    mem_free(row);
    return s;
}
