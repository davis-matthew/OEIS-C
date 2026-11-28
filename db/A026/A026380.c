/*
 * A026380  a(n) = T(n,[ n/2 ]), where T is the array in A026374.
 * https://oeis.org/A026380
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n+1, floor((n+1)/2)), T the triangle of A026374
 *            (T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k) for odd n, plus
 *            T(n-2,k-1) for even n). This matches the listed terms
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t R = (size_t)n + 1;
    size_t K = R / 2;
    seq_t *p2 = mem_new(seq_t, R + 2);
    seq_t *p1 = mem_new(seq_t, R + 2);
    seq_t *cur = mem_new(seq_t, R + 2);
    seq_t res;
    p1[0] = 1; /* row 0 */
    if (R == 0) {
        res = p1[0];
    } else {
        for (size_t r = 1; r <= R; ++r) {
            cur[0] = 1;
            cur[r] = 1;
            for (size_t k = 1; k + 1 <= r; ++k) {
                seq_t v = p1[k - 1] + p1[k];
                if (r % 2 == 0) v = v + p2[k - 1];
                cur[k] = v;
            }
            seq_t *t = p2;
            p2 = p1;
            p1 = cur;
            cur = t;
        }
        res = p1[K];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
