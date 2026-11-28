/*
 * A026653  a(n) = T(2n-1,n-2), T given by A026648.
 * https://oeis.org/A026653
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n-2), where T(n,0)=T(n,n)=1 and, for 1<=k<=n-1,
 *            T(n,k) = T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k odd,
 *            else T(n,k) = T(n-1,k-1)+T(n-1,k). Rows are computed by rolling
 *            DP
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 16, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return 1;
    size_t K = (size_t)(n - 2);
    size_t R = (size_t)(2 * n - 1);
    seq_t *p2 = mem_new(seq_t, K + 1);
    seq_t *p1 = mem_new(seq_t, K + 1);
    seq_t *cur = mem_new(seq_t, K + 1);
    /* row 0 */
    p2[0] = 1;
    /* row 1 */
    p1[0] = 1;
    p1[1] = 1; /* K >= 1 here */
    for (size_t r = 2; r <= R; ++r) {
        cur[0] = 1;
        size_t lim = (r < K) ? r : K;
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
    seq_t res = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
