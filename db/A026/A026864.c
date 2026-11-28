/*
 * A026864  T(2n,n+4), T given by A026747.
 * https://oeis.org/A026864
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n, n+4), where T = A026747: T(n,0)=T(n,n)=1; for n>=2,
 *            1<=k<=n-1: T(n,k) = T(n-1,k-1) + T(n-2,k-1) + T(n-1,k) if n even
 *            and k<=n/2, else T(n-1,k-1) + T(n-1,k)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 17, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n * 2;
    size_t K = (size_t)n + 4;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cu = mem_new(seq_t, N + 2);
    seq_t res;

    /* row 0 in p2, row 1 in p1 */
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;
    for (size_t r = 2; r <= N; ++r) {
        cu[0] = 1;
        cu[r] = 1;
        for (size_t k = 1; k + 1 <= r; ++k) {
            if ((r & 1) == 0 && k <= r / 2)
                cu[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cu[k] = p1[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    res = (N >= 2) ? p1[K] : (seq_t)1;
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return res;
}
