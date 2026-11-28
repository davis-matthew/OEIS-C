/*
 * A026749  a(n) = T(2n,n-1), T given by A026747.
 * https://oeis.org/A026749
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-1), where T is A026747: T(n,0)=T(n,n)=1; for n>=2,
 *            1<=k<=n-1, T(n,k) = T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and
 *            k<=n/2, else T(n-1,k-1)+T(n-1,k). Computed with rolling rows,
 *            keeping only columns 0..n-1
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 29, u128 n <= 57,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t cols = n; /* columns 0..n-1 */
    seq_t *p2 = mem_new(seq_t, cols + 1);
    seq_t *p1 = mem_new(seq_t, cols + 1);
    seq_t *cur = mem_new(seq_t, cols + 1);
    idx_t last = 2 * n;
    for (idx_t m = 0; m <= last; ++m) {
        cur[0] = 1;
        idx_t kmax = (m >= 1) ? m - 1 : 0;
        if (kmax > cols - 1) kmax = cols - 1;
        if (m >= 2 || m == 1) {
            for (idx_t k = 1; k <= kmax; ++k) {
                if (m >= 2 && (m & 1) == 0 && k <= m / 2) {
                    cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
                } else {
                    cur[k] = p1[k - 1] + p1[k];
                }
            }
        }
        if (m <= cols - 1) cur[m] = 1;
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
