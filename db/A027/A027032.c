/*
 * A027032  a(n) = T(n,2n-8), T given by A027023.
 * https://oeis.org/A027032
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,2n-8), where T is the Tribonacci array A027023:
 *            T(r,0)=T(r,1)=T(r,2r)=1 (r>=1), T(r,2)=1 (r>=2), T(0,0)=1,
 *            T(r,k) = T(r-1,k-3)+T(r-1,k-2)+T(r-1,k-1) for 3<=k<=2r-1
 * Range:     u8 n <= 9, u16 n <= 13, u32 n <= 23, u64 n <= 43, u128 n <= 84,
 *            big any n
 * Validated: full, pass, 747 terms through n = 750 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)(2 * n + 2);
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    prev[0] = (seq_t)1; /* row 0 */
    for (idx_t r = 1; r <= n; ++r) {
        size_t last = (size_t)(2 * r);
        cur[0] = (seq_t)1;
        cur[1] = (seq_t)1;
        cur[last] = (seq_t)1;
        if (r >= 2) {
            cur[2] = (seq_t)1;
            for (size_t k = 3; k + 1 <= last; ++k)
                cur[k] = prev[k - 3] + prev[k - 2] + prev[k - 1];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[(size_t)(2 * n - 8)];
    mem_free(prev);
    mem_free(cur);
    return res;
}
