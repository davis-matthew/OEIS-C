/*
 * A026973  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+2), with T given by A026648.
 * https://oeis.org/A026973
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+2), where T is A026648:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1,
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even and k odd, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 16, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    /* row 0 in p2, row 1 in p1 */
    p2[0] = 1;
    p1[0] = 1;
    p1[1] = 1;
    for (size_t r = 2; r <= N; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            if ((r % 2 == 0) && (k % 2 == 1))
                cur[k] = p1[k - 1] + p2[k - 1] + p1[k];
            else
                cur[k] = p1[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    /* row N is in p1 */
    seq_t s = 0;
    for (size_t k = 0; k + 2 <= N; ++k)
        s += p1[k] * p1[k + 2];
    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return s;
}
