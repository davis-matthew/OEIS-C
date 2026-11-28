/*
 * A172010  a(n) = 2*A142458(2*n, n)/(n+1).
 * https://oeis.org/A172010
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A142458(2*n, n)/(n+1), where A142458 is the triangle
 *            T(r,k) with T(r,1) = T(r,r) = 1 and T(r,k) =
 *            (3*r-3*k+1)*T(r-1,k-1) + (3*k-2)*T(r-1,k)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 8, u128 n <= 13,
 *            big any n
 * Validated: full, pass, 190 terms through n = 190 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    row[1] = (seq_t)1;
    idx_t R = 2 * n;
    for (idx_t i = 2; i <= R; ++i)
    {
        idx_t top = i < n ? i : n;
        for (idx_t k = top; k >= 2; --k)
        {
            if (k == i)
                row[k] = (seq_t)1;
            else
                row[k] = (seq_t)(3 * i - 3 * k + 1) * row[k - 1]
                       + (seq_t)(3 * k - 2) * row[k];
        }
        row[1] = (seq_t)1;
    }
    seq_t t = row[n];
    mem_free(row);
    return (seq_t)2 * t / ((seq_t)n + 1);
}
