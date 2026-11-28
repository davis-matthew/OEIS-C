/*
 * A026946  Self-convolution of array T given by A026374.
 * https://oeis.org/A026946
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n-k), where T is the triangle
 *            A026374: T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k) for odd n;
 *            T(n,k)=T(n-1,k-1)+T(n-1,k)+T(n-2,k-1) for even n
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *pp = mem_new(seq_t, N + 2); /* row r-2 */
    seq_t *p  = mem_new(seq_t, N + 2); /* row r-1 */
    seq_t *c  = mem_new(seq_t, N + 2); /* row r   */
    p[0] = 1; /* row 0 */
    if (N == 0) {
        seq_t res = 1;
        mem_free(pp); mem_free(p); mem_free(c);
        return res;
    }
    for (size_t r = 1; r <= N; ++r) {
        c[0] = 1;
        c[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            seq_t v = p[k - 1] + p[k];
            if (r % 2 == 0) v += pp[k - 1];
            c[k] = v;
        }
        seq_t *t = pp; pp = p; p = c; c = t;
    }
    seq_t sum = 0;
    for (size_t k = 0; k <= N; ++k) sum += p[k] * p[N - k];
    mem_free(pp); mem_free(p); mem_free(c);
    return sum;
}
