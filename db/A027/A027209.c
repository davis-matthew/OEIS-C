/*
 * A027209  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026725.
 * https://oeis.org/A027209
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), T = A026725 row n:
 *            T(n,0)=T(n,n)=1, T(n,k)=T(n-1,k-1)+T(n-1,k), plus T(n-2,k-1) if
 *            n odd and k=(n-1)/2
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 16, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 3);
    seq_t *p1 = mem_new(seq_t, N + 3);
    seq_t *cu = mem_new(seq_t, N + 3);
    p1[0] = 1; /* row 0 */
    for (size_t r = 1; r <= N; ++r) {
        /* cur holds stale data; overwrite fully for 0..r */
        cu[0] = 1;
        cu[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            if ((r & 1U) && k == (r - 1) / 2)
                cu[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cu[k] = p1[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    /* row N is now in p1 (for N>=1) */
    seq_t s = 0;
    for (size_t k = 0; k + 2 <= N; ++k)
        s += p1[k] * p1[k + 2];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return s;
}
