/*
 * A027207  Self-convolution of row n of array T given by A026725.
 * https://oeis.org/A027207
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n-k), where T is A026725:
 *            T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k), plus T(n-2,k-1)
 *            when n is odd and k=(n-1)/2
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 16, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t m = (size_t)n + 1;
    seq_t *p2 = mem_new(seq_t, m);
    seq_t *p1 = mem_new(seq_t, m);
    seq_t *c  = mem_new(seq_t, m);
    p1[0] = 1;
    for (idx_t r = 1; r <= n; ++r) {
        c[0] = 1;
        c[r] = 1;
        for (idx_t k = 1; k < r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if ((r & 1) && k == (r - 1) / 2)
                v += p2[k - 1];
            c[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = c;
        c = t;
    }
    seq_t sum = 0;
    for (idx_t k = 0; k <= n; ++k)
        sum += p1[k] * p1[n - k];
    mem_free(p2);
    mem_free(p1);
    mem_free(c);
    return sum;
}
