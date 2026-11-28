/*
 * A026117  T(n,[ n/2 ]), where T is the array defined in A026105.
 * https://oeis.org/A026117
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), where T is the triangle of A026105:
 *            T(i,0)=1; T(1,1)=1; T(2,1)=T(2,2)=1; for i>=3, j>=1: T(i,j) =
 *            T(i-1,j-2) + T(i-1,j-1) + T(i-1,j) (missing indices are 0)
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 27, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)1;
    idx_t k = n / 2;
    seq_t *prev = mem_new(seq_t, (size_t)(n + 2));
    seq_t *curr = mem_new(seq_t, (size_t)(n + 2));
    if (!prev || !curr) {
        if (prev) mem_free(prev);
        if (curr) mem_free(curr);
        return 0;
    }
    prev[0] = 1; prev[1] = 1; prev[2] = 1;   /* row 2 */
    for (idx_t i = 3; i <= n; ++i) {
        curr[0] = 1;
        for (idx_t j = 1; j <= i; ++j) {
            seq_t s = 0;
            if (j >= 2) s += prev[j - 2];
            s += prev[j - 1];
            if (j < i) s += prev[j];
            curr[j] = s;
        }
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t result = prev[k];
    mem_free(prev);
    mem_free(curr);
    return result;
}
