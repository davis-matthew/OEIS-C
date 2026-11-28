/*
 * A027227  a(n) = Sum_{k=0..n} (k+1) * A026747(n, k).
 * https://oeis.org/A027227
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,k), where T = A026747:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k) = T(n-1,k-1) + T(n-1,k) +
 *            (T(n-2,k-1) if n even and k<=n/2 else 0)
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 25, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cu = mem_new(seq_t, N + 2);
    /* row 0 */
    p1[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        cu[0] = 1;
        cu[r] = 1;
        for (size_t k = 1; k + 1 <= r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if (r >= 2 && (r & 1) == 0 && k <= r / 2) v += p2[k - 1];
            cu[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    seq_t s = 0;
    for (size_t k = 0; k <= N; ++k) {
        s += (seq_t)(k + 1) * p1[k];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return s;
}
