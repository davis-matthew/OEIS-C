/*
 * A047090  Sum{T(i,n-i): i=0,1,...,n}, array T as in A047089.
 * https://oeis.org/A047090
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), where T(0,y) = T(x,0) = 1 and
 *            T(x,y) = T(x-1,y) + (x == 2*y-1 ? 0 : T(x,y-1)) for x,y > 0
 *            (array of A047089)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    seq_t *col = mem_new(seq_t, m + 1);
    seq_t total = 0;
    size_t y, x;
    if (!col) return (seq_t)0;
    for (y = 0; y <= m; ++y) col[y] = (seq_t)1;
    total += col[m];                      /* x = 0, y = m */
    for (x = 1; x <= m; ++x) {
        size_t maxy = m - x;
        for (y = 1; y <= maxy; ++y) {
            if (x != 2 * y - 1)
                col[y] = col[y] + col[y - 1];
        }
        total += col[maxy];
    }
    mem_free(col);
    return total;
}
