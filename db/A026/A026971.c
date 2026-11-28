/*
 * A026971  Self-convolution of array T given by A026648.
 * https://oeis.org/A026971
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)^2, where T is the triangle A026648:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k), plus
 *            T(n-2,k-1) when n is even and k is odd
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    seq_t sum;
    size_t r, k;

    /* row 0 */
    p2[0] = 1;
    if (N == 0) {
        mem_free(p2); mem_free(p1); mem_free(cur);
        return 1;
    }
    /* row 1 */
    p1[0] = 1; p1[1] = 1;
    for (r = 2; r <= N; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (k = 1; k < r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if ((r % 2 == 0) && (k % 2 == 1)) v += p2[k - 1];
            cur[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    /* p1 holds row N */
    sum = 0;
    for (k = 0; k <= N; ++k) sum += p1[k] * p1[k];
    mem_free(p2); mem_free(p1); mem_free(cur);
    return sum;
}
