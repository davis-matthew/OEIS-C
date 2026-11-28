/*
 * A027239  Self-convolution of row n of array T given by A026769.
 * https://oeis.org/A027239
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n-k), where T is A026769:
 *            T(n,0)=T(n,n)=1; T(2,1)=2; for n>=3, 1<=k<=n-1:
 *            T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if k<=(n-1)/2, else
 *            T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2);
    seq_t *p1 = mem_new(seq_t, N + 2);
    seq_t *cu = mem_new(seq_t, N + 2);
    p1[0] = 1; /* row 0 */
    for (size_t r = 1; r <= N; ++r) {
        cu[0] = 1;
        cu[r] = 1;
        for (size_t c = 1; c < r; ++c) {
            if (r == 2 && c == 1) {
                cu[c] = 2;
            } else if (r >= 3 && c <= (r - 1) / 2) {
                cu[c] = p1[c - 1] + p2[c - 1] + p1[c];
            } else {
                cu[c] = p1[c - 1] + p1[c];
            }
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
