/*
 * A026331  a(n) = T(2n-1,n), where T is the array in A026323.
 * https://oeis.org/A026331
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n), where T is the triangle of A026323: T(0,0)=1,
 *            T(0,1)=T(0,2)=0; T(n,0)=1; T(n,1)=T(n-1,0)+T(n-1,1);
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for 2<=k<=n+1;
 *            T(n,n+2)=T(n-1,n)+T(n-1,n+1)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t target = (size_t)(2 * n - 1);
    size_t len = target + 4;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    prev[0] = 1; /* row 0: 1,0,0 */
    for (size_t r = 1; r <= target; ++r) {
        cur[0] = 1;
        cur[1] = prev[0] + prev[1];
        for (size_t k = 2; k <= r + 2; ++k)
            cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        for (size_t k = r + 3; k < len; ++k)
            cur[k] = 0;
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[(size_t)n];
    mem_free(prev);
    mem_free(cur);
    return res;
}
