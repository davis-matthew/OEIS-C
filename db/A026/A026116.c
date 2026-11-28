/*
 * A026116  T(2n,n+1), where T is the array defined in A026105.
 * https://oeis.org/A026116
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n+1) where T is the array of A026105: T(i,0)=1;
 *            T(1,1)=1; T(2,1)=T(2,2)=1; for i>=3, j>=1: T(i,j) =
 *            T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) (missing indices are 0)
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n;
    seq_t *t = mem_new(seq_t, R + 3);
    if (!t) return 0;
    t[0] = 1; t[1] = 1; t[2] = 1;          /* row 2 */
    for (idx_t r = 3; r <= R; ++r) {
        for (idx_t j = r; j >= 1; --j) {
            seq_t v = t[j - 1] + t[j];
            if (j >= 2) v += t[j - 2];
            t[j] = v;
        }
        t[0] = 1;
    }
    seq_t res = t[n + 1];
    mem_free(t);
    return res;
}
