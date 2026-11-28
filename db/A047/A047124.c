/*
 * A047124  T(n,n-2), array T as in A047120.
 * https://oeis.org/A047124
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-2), where T(h,k) counts up/right lattice paths from
 *            (0,0) to (h,k) that meet the line y = x/4 only at lattice
 *            points. Computed by DP over columns: T(i,j) = T(i-1,j) + [up
 *            step allowed] T(i,j-1), where the up step at x=i from y=j-1 to
 *            y=j is forbidden iff i%4 != 0 and floor(i/4) == j-...
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 19, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t h = n, k = n - 2;
    seq_t *col = mem_new(seq_t, (size_t)(k + 1));
    if (!col) return (seq_t)0;
    /* column i = 0: T(0,j) = 1 for all j */
    for (idx_t j = 0; j <= k; ++j) col[j] = (seq_t)1;
    for (idx_t i = 1; i <= h; ++i) {
        /* col[0] stays 1 */
        for (idx_t j = 1; j <= k; ++j) {
            bool forbidden = (i % 4 != 0) && (i / 4 == j - 1);
            if (!forbidden) col[j] = col[j] + col[j - 1];
        }
    }
    seq_t r = col[k];
    mem_free(col);
    return r;
}
