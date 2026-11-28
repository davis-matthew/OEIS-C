/*
 * A047049  T(2n,n), array T as in A047040.
 * https://oeis.org/A047049
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n) in A047040, i.e. the number of up/right lattice
 *            paths from (0,0) to (2n,n) that never touch the line y=3x/4
 *            except at x=0 or x=2n. Computed by DP on the points strictly
 *            below the line. a(0) = 1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 21, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    idx_t H = 2 * n;
    seq_t *row = mem_new(seq_t, (size_t)n + 1);
    row[0] = 1;
    for (idx_t h = 1; h <= H; ++h) {
        for (idx_t k = 0; k <= n; ++k) {
            if (4 * k < 3 * h) {
                seq_t v = row[k];
                if (k > 0) v += row[k - 1];
                row[k] = v;
            } else {
                row[k] = 0;
            }
        }
    }
    seq_t res = row[n];
    mem_free(row);
    return res;
}
