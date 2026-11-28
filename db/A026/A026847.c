/*
 * A026847  a(n) = T(n,m) + T(n,m+1) + ... + T(n,n), where m=[ (n+1)/2 ], T
 *          given by A026725.
 * https://oeis.org/A026847
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=m..n} T(n,k), m=floor((n+1)/2), T = A026725:
 *            T(n,0)=T(n,n)=1; T(n,k)=T(n-1,k-1)+T(n-1,k), plus T(n-2,k-1) if
 *            n odd and k=(n-1)/2
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *rows[3];
    rows[0] = mem_new(seq_t, len);
    rows[1] = mem_new(seq_t, len);
    rows[2] = mem_new(seq_t, len);
    seq_t *pp = rows[0], *p = rows[1], *c = rows[2];
    c[0] = 1;
    for (idx_t r = 1; r <= n; ++r) {
        seq_t *tmp = pp;
        pp = p;
        p = c;
        c = tmp;
        c[0] = 1;
        c[r] = 1;
        for (idx_t k = 1; k < r; ++k) {
            if ((r & 1U) != 0U && k == (r - 1) / 2)
                c[k] = p[k - 1] + pp[k - 1] + p[k];
            else
                c[k] = p[k - 1] + p[k];
        }
    }
    seq_t sum = 0;
    for (idx_t k = (n + 1) / 2; k <= n; ++k)
        sum += c[k];
    mem_free(rows[0]);
    mem_free(rows[1]);
    mem_free(rows[2]);
    return sum;
}
