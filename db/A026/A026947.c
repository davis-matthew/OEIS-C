/*
 * A026947  a(n) = Sum_{k=0..n-1} T(n,k) * T(n,k+1), with T given by A026374.
 * https://oeis.org/A026947
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n,k)*T(n,k+1), T = A026374:
 *            T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k) for odd n, plus
 *            T(n-2,k-1) for even n
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 15, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *pp = mem_new(seq_t, N + 2);
    seq_t *p  = mem_new(seq_t, N + 2);
    seq_t *c  = mem_new(seq_t, N + 2);
    p[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        c[0] = 1;
        c[r] = 1;
        for (size_t k = 1; k < r; ++k) {
            if (r % 2 == 1) {
                c[k] = p[k - 1] + p[k];
            } else {
                c[k] = p[k - 1] + p[k] + pp[k - 1];
            }
        }
        seq_t *t = pp;
        pp = p;
        p = c;
        c = t;
    }
    /* p now holds row N */
    seq_t s = 0;
    for (size_t k = 0; k < N; ++k) {
        s += p[k] * p[k + 1];
    }
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return s;
}
