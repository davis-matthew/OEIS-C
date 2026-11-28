/*
 * A027146  a(n) = A027144(2n, n-1).
 * https://oeis.org/A027146
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A027144(2n, n-1) = T(2n, n-1), where T is the triangle of
 *            A027144 with T(n,0)=1, T(1,1)=2 and even n:
 *            T(n,k)=T(n-2,k-1)+T(n-1,k-1)+T(n-1,k) (odd k<n),
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) (even k<n), T(n,n)=T(n-1,n-1); odd n:
 *            T(n,k)=T(n,k-1)+T(n-1,k-1)+T(n-1,k) (odd k<n),
 *            T(n,k)=T(n-1,k-1)+T(n-1,k)...
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n;
    idx_t K = n - 1;
    idx_t sz = R + 2;
    seq_t *pp = mem_new(seq_t, sz);
    seq_t *p = mem_new(seq_t, sz);
    seq_t *c = mem_new(seq_t, sz);
    pp[0] = 1;
    p[0] = 1;
    p[1] = 2;
    for (idx_t r = 2; r <= R; ++r) {
        bool even_n = (r % 2 == 0);
        c[0] = 1;
        for (idx_t k = 1; k <= r; ++k) {
            if (k == r) {
                if (even_n) c[k] = p[k - 1];
                else c[k] = p[k - 1] + c[k - 1];
            } else if (k % 2 == 1) {
                if (even_n) c[k] = pp[k - 1] + p[k - 1] + p[k];
                else c[k] = c[k - 1] + p[k - 1] + p[k];
            } else {
                c[k] = p[k - 1] + p[k];
            }
        }
        seq_t *t = pp;
        pp = p;
        p = c;
        c = t;
    }
    seq_t res = p[K];
    mem_free(pp);
    mem_free(p);
    mem_free(c);
    return res;
}
