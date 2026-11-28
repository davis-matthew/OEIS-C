/*
 * A128181  A007318 * A128179 as infinite lower triangular matrices.
 * https://oeis.org/A128181
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = k * Sum_{j=k..n, j-k even} binomial(n-1,j-1), i.e.
 *            A007318 * A128179 with A128179(j,k) = k if j-k even else 0; a(n)
 *            read by rows, offset 1
 * Range:     u8 n <= 37, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n)
        r++;
    idx_t k = n - (r - 1) * r / 2; /* 1..r */
    idx_t m = r - 1;

    seq_t *row = mem_new(seq_t, (size_t)r + 1);
    row[0] = 1;
    for (idx_t i = 1; i <= m; i++) {
        for (idx_t j = i; j >= 1; j--)
            row[j] = row[j] + row[j - 1];
    }

    seq_t s = 0;
    for (idx_t i = k - 1; i <= m; i += 2)
        s += row[i];

    mem_free(row);
    return s * (seq_t)k;
}
