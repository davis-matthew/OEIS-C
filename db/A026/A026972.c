/*
 * A026972  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+1), with T given by A026648.
 * https://oeis.org/A026972
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+1), T = A026648:
 *            T(n,0)=T(n,n)=1; for 1<=k<=n-1, T(n,k)=T(n-1,k-1)+T(n-1,k), plus
 *            T(n-2,k-1) if n even and k odd
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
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
    seq_t result = 0;

    /* row 0 is in p1 */
    p1[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        cur[0] = 1;
        cur[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if (r >= 2 && (r % 2 == 0) && (k % 2 == 1))
                v += p2[k - 1];
            cur[k] = v;
        }
        if (r == N) {
            for (size_t k = 0; k < N; ++k)
                result += cur[k] * cur[k + 1];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cur);
    return result;
}
