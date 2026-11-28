/*
 * A026756  a(n) = Sum_{i=0..n} Sum_{j=0..n} T(i,j), T given by A026747.
 * https://oeis.org/A026756
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), where T is the triangle
 *            A026747: T(i,0)=T(i,i)=1; for i>=2, 1<=k<=i-1: T(i,k) =
 *            T(i-1,k-1)+T(i-2,k-1)+T(i-1,k) if i is even and k<=i/2, else
 *            T(i,k) = T(i-1,k-1)+T(i-1,k)
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 27, u64 n <= 55, u128 n <= 111,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 1;
    seq_t *p2 = mem_new(seq_t, len);
    seq_t *p1 = mem_new(seq_t, len);
    seq_t *c  = mem_new(seq_t, len);
    seq_t total = 0;

    for (idx_t r = 0; r <= n; ++r) {
        c[0] = 1;
        if (r >= 1) c[r] = 1;
        for (idx_t k = 1; k + 1 <= r; ++k) {
            seq_t v = p1[k - 1] + p1[k];
            if ((r & 1) == 0 && k <= r / 2) v += p2[k - 1];
            c[k] = v;
        }
        for (idx_t k = 0; k <= r; ++k) total += c[k];
        seq_t *t = p2;
        p2 = p1;
        p1 = c;
        c = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(c);
    return total;
}
