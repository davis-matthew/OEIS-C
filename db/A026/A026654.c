/*
 * A026654  a(n) = T(n,[ n/2 ]), T given by A026648.
 * https://oeis.org/A026654
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), T from A026648: T(n,0)=T(n,n)=1; for
 *            1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k
 *            odd, else T(n,k)=T(n-1,k-1)+T(n-1,k). Computed by row DP up to
 *            column floor(n/2)
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t K = N / 2;
    seq_t *p2 = mem_new(seq_t, K + 2);
    seq_t *p1 = mem_new(seq_t, K + 2);
    seq_t *cur = mem_new(seq_t, K + 2);
    seq_t res;
    p1[0] = 1; /* row 0 */
    for (size_t r = 1; r <= N; ++r) {
        size_t lim = (r < K) ? r : K;
        cur[0] = 1;
        for (size_t k = 1; k <= lim; ++k) {
            if (k == r) {
                cur[k] = 1;
            } else if ((r % 2 == 0) && (k % 2 == 1)) {
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            } else {
                cur[k] = p1[k - 1] + p1[k];
            }
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
