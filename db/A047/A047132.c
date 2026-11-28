/*
 * A047132  T(n,n), array T as in A047130.
 * https://oeis.org/A047132
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n) of A047130; DP T(i,j) = T(i,j-1) + [4i<=3j or
 *            4i>=3j+4]*T(i-1,j), T(0,j)=1, T(0,0)=1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 18, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)n + 1;
    seq_t *row = mem_new(seq_t, m);
    if (!row) return (seq_t)0;
    for (size_t j = 0; j < m; ++j) row[j] = (seq_t)1;
    for (size_t i = 1; i < m; ++i) {
        for (size_t j = 0; j < m; ++j) {
            seq_t val = 0;
            if (j > 0) val = row[j - 1];
            if ((4 * i <= 3 * j) || (4 * i >= 3 * j + 4)) val += row[j];
            row[j] = val;
        }
    }
    seq_t result = row[m - 1];
    mem_free(row);
    return result;
}
