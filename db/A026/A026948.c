/*
 * A026948  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026374.
 * https://oeis.org/A026948
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), with T the triangle
 *            A026374 (rows n>=0). T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k)
 *            for odd n; T(n,k)=T(n-1,k-1)+T(n-1,k)+T(n-2,k-1) for even n,
 *            1<=k<=n-1
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 3);
    seq_t *p1 = mem_new(seq_t, N + 3);
    seq_t *cur = mem_new(seq_t, N + 3);
    p2[0] = 1;            /* row 0 */
    p1[0] = 1; p1[1] = 1; /* row 1 */
    for (size_t r = 2; r <= N; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if (r % 2 == 0) v = v + p2[k - 1];
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    seq_t *row = (N >= 2) ? p1 : p1;
    seq_t s = 0;
    for (size_t k = 0; k + 2 <= N; ++k) {
        s = s + row[k] * row[k + 2];
    }
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
