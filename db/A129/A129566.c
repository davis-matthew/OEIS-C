/*
 * A129566  A007318 * A129565.
 * https://oeis.org/A129566
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{j=k..r} C(r,j) * A129565(j,k), with rows
 *            0-indexed; A129565(j,k) = 1 for even j, and for odd j it is 1
 *            iff 2k >= j+1 (else 0). a(n) = T(r,k) where n-1 = r*(r+1)/2 + k,
 *            0 <= k <= r
 * Range:     u8 n <= 45, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= m)
        r++;
    idx_t k = m - r * (r + 1) / 2;

    seq_t *row = mem_new(seq_t, r + 2);
    row[0] = 1;
    for (idx_t i = 1; i <= r; i++) {
        for (idx_t j = i; j >= 1; j--)
            row[j] = row[j] + row[j - 1];
    }

    seq_t sum = 0;
    for (idx_t j = k; j <= r; j++) {
        bool one;
        if ((j & 1) == 0)
            one = true;
        else
            one = (j + 1 <= 2 * k);
        if (one)
            sum += row[j];
    }
    mem_free(row);
    return sum;
}
