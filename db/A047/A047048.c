/*
 * A047048  T(n,n+3), array T as in A047040; T(n+3,n), array T given by
 *          A047050.
 * https://oeis.org/A047048
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+3) where T(h,k) counts lattice paths (up/right unit
 *            steps) from (0,0) to (h,k) never touching the line y=3x/4 except
 *            at x=0 or x=h; computed by DP over the region above the line
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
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
    idx_t H = n;
    idx_t K = n + 3;
    seq_t *row = mem_new(seq_t, (size_t)K + 1);
    if (!row) return (seq_t)0;

    /* column h = 0: only the vertical path, all points are valid */
    for (idx_t k = 0; k <= K; ++k) row[k] = (seq_t)1;

    for (idx_t h = 1; h <= H; ++h) {
        for (idx_t k = 0; k <= K; ++k) {
            long long D = 4LL * (long long)k - 3LL * (long long)h;
            if (D > 0) {
                seq_t v = row[k];
                if (k > 0) v += row[k - 1];
                row[k] = v;
            } else {
                row[k] = (seq_t)0;
            }
        }
    }
    seq_t res = row[K];
    mem_free(row);
    return res;
}
