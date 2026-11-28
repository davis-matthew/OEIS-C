/*
 * A026750  a(n) = T(2n,n-2), T given by A026747.
 * https://oeis.org/A026750
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n,n-2), T = A026747: T(n,0)=T(n,n)=1; for 1<=k<=n-1,
 *            T(n,k) = T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k<=n/2,
 *            else T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 29, u128 n <= 57,
 *            big any n
 * Validated: full, pass, 499 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t K = n - 2;          /* n >= 2 */
    idx_t N = 2 * n;
    seq_t *p2 = mem_new(seq_t, (size_t)K + 1);
    seq_t *p1 = mem_new(seq_t, (size_t)K + 1);
    seq_t *cur = mem_new(seq_t, (size_t)K + 1);
    seq_t result;

    for (idx_t r = 0; r <= N; ++r) {
        cur[0] = 1;
        idx_t lim = (r < K) ? r : K;
        for (idx_t k = 1; k <= lim; ++k) {
            if (k == r) {
                cur[k] = 1;
            } else if ((r & 1) == 0 && k <= r / 2) {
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
    result = p1[K];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
