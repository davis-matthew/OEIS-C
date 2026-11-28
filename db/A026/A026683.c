/*
 * A026683  T(2n,n-1), T given by A026681.
 * https://oeis.org/A026683
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-1), T = A026681: T(n,0)=T(n,n)=1; for 1<=k<=n-1,
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) if k or n-k is even and <=
 *            2*floor(n/4), else T(n-1,k-1)+T(n-2,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cols = (size_t)n;            /* columns 0..n-1 */
    seq_t *p2 = mem_new(seq_t, cols);
    seq_t *p1 = mem_new(seq_t, cols);
    seq_t *cur = mem_new(seq_t, cols);
    p1[0] = 1;                          /* row 0 */
    idx_t rows = 2 * n;
    for (idx_t r = 1; r <= rows; ++r) {
        size_t lim = (r < (idx_t)(cols - 1)) ? (size_t)r : cols - 1;
        idx_t M = 2 * (r / 4);
        for (size_t k = 0; k <= lim; ++k) {
            if (k == 0 || (idx_t)k == r) {
                cur[k] = 1;
            } else {
                idx_t kk = (idx_t)k;
                idx_t nk = r - kk;
                bool cond = (((kk & 1U) == 0) && kk <= M) ||
                            (((nk & 1U) == 0) && nk <= M);
                if (cond)
                    cur[k] = p1[k - 1] + p1[k];
                else
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            }
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t res = p1[cols - 1];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return res;
}
