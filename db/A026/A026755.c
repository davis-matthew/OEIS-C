/*
 * A026755  a(n) = Sum_{k=0..floor(n/2)} T(n,k), T given by A026747.
 * https://oeis.org/A026755
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)} T(n,k), T = A026747:
 *            T(n,0)=T(n,n)=1; for n>=2, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k<=n/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 56, u128 n <= 111,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t sz = (size_t)n + 2;
    seq_t *p2 = mem_new(seq_t, sz);   /* row m-2 */
    seq_t *p1 = mem_new(seq_t, sz);   /* row m-1 */
    seq_t *cu = mem_new(seq_t, sz);   /* row m   */
    seq_t res = 0;

    for (idx_t m = 0; m <= n; ++m) {
        if (m < 2) {
            for (idx_t k = 0; k <= m; ++k) cu[k] = 1;
        } else {
            cu[0] = 1;
            cu[m] = 1;
            bool even = ((m & 1) == 0);
            for (idx_t k = 1; k + 1 <= m; ++k) {
                if (even && k <= m / 2)
                    cu[k] = p1[k - 1] + p2[k - 1] + p1[k];
                else
                    cu[k] = p1[k - 1] + p1[k];
            }
        }
        if (m == n) {
            for (idx_t k = 0; k <= n / 2; ++k) res += cu[k];
            break;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
