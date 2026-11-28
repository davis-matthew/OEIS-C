/*
 * A026986  Self-convolution of array T given by A026681.
 * https://oeis.org/A026986
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n-k), where T is A026681 as a
 *            triangle (T(n,0)=T(n,n)=1; for 1<=k<=n-1,
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) if k or n-k is even and <=
 *            2*floor(n/4), else T(n-1,k-1)+T(n-2,k-1)+T(n-1,k))
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cu = mem_new(seq_t, N + 2);
    p1[0] = 1; /* row 0 */
    for (size_t r = 1; r <= N; ++r) {
        size_t M = 2 * (r / 4);
        cu[0] = 1;
        cu[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            size_t nk = r - k;
            bool cond = ((k % 2 == 0) && k <= M) || ((nk % 2 == 0) && nk <= M);
            if (cond)
                cu[k] = p1[k - 1] + p1[k];
            else
                cu[k] = p1[k - 1] + p2[k - 1] + p1[k];
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    seq_t s = 0;
    for (size_t k = 0; k <= N; ++k)
        s += p1[k] * p1[N - k];
    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return s;
}
