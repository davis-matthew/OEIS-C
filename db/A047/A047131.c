/*
 * A047131  a(n) = Sum_{i=0..n} A047130(i, n-i).
 * https://oeis.org/A047131
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A047130(i, n-i), where T(i,j) = T(i,j-1) +
 *            [4i<=3j or 4i>=3j+4]*T(i-1,j), T(0,0)=1; computed by row-wise DP
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 65, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t w = (size_t)n + 1;
    seq_t *prev = mem_new(seq_t, w);
    seq_t *cur = mem_new(seq_t, w);
    seq_t total = 0;
    for (size_t i = 0; i <= (size_t)n; i++) {
        size_t jmax = (size_t)n - i;
        for (size_t j = 0; j <= jmax; j++) {
            seq_t val = 0;
            if (i == 0 && j == 0) {
                val = 1;
            } else {
                if (j > 0) val += cur[j - 1];
                if (i > 0) {
                    if (4 * i <= 3 * j || 4 * i >= 3 * j + 4) val += prev[j];
                }
            }
            cur[j] = val;
        }
        total += cur[jmax];
        seq_t *t = prev; prev = cur; cur = t;
    }
    mem_free(prev);
    mem_free(cur);
    return total;
}
