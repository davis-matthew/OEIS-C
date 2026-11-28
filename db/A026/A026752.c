/*
 * A026752  a(n) = T(2n-1,n-2), T given by A026747.
 * https://oeis.org/A026752
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1, n-2), where T is A026747: T(m,0)=T(m,m)=1; for
 *            1<=k<=m-1, T(m,k) = T(m-1,k-1) + T(m-2,k-1) + T(m-1,k) if m is
 *            even and k<=m/2, else T(m,k) = T(m-1,k-1) + T(m-1,k). Computed
 *            by rolling rows, columns up to n-2 only
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 15, u64 n <= 29, u128 n <= 57,
 *            big any n
 * Validated: full, pass, 499 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 2 * n - 1;
    idx_t c = n - 2;
    seq_t *p2 = mem_new(seq_t, (size_t)c + 2);
    seq_t *p1 = mem_new(seq_t, (size_t)c + 2);
    seq_t *cur = mem_new(seq_t, (size_t)c + 2);
    seq_t result;

    /* row 0 in p2, row 1 in p1 */
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;

    for (idx_t m = 2; m <= r; ++m) {
        idx_t lim = (m < c) ? m : c;
        cur[0] = 1;
        for (idx_t k = 1; k <= lim; ++k) {
            if (k == m) {
                cur[k] = 1;
            } else if ((m & 1) == 0 && k <= m / 2) {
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
    result = p1[c];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
