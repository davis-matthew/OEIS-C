/*
 * A174527  Triangle T(n,m) = 2*A022167(n,m) - binomial(n, m), 0 <= m <= n,
 *          read by rows.
 * https://oeis.org/A174527
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,m) = 2*A022167(n,m) - binomial(n,m), where A022167(n,m) =
 *            [n,m]_3 (Gaussian binomial, q=3); G(i,j) = G(i-1,j-1) +
 *            3^j*G(i-1,j), G(i,0)=G(i,i)=1
 * Range:     u8 n <= 16, u16 n <= 23, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *g = mem_new(seq_t, (size_t)(r + 2));
    seq_t *c = mem_new(seq_t, (size_t)(r + 2));
    seq_t *p = mem_new(seq_t, (size_t)(r + 2));
    if (!g || !c || !p) {
        mem_free(g); mem_free(c); mem_free(p);
        return (seq_t)0;
    }
    p[0] = (seq_t)1;
    for (idx_t i = 1; i <= r; ++i)
        p[i] = p[i - 1] * 3;

    g[0] = (seq_t)1;
    c[0] = (seq_t)1;
    for (idx_t i = 1; i <= r; ++i) {
        g[i] = (seq_t)0;
        c[i] = (seq_t)0;
        for (idx_t j = i; j >= 1; --j) {
            g[j] = g[j - 1] + p[j] * g[j];
            c[j] = c[j - 1] + c[j];
        }
    }

    seq_t result = (seq_t)2 * g[k] - c[k];
    mem_free(g); mem_free(c); mem_free(p);
    return result;
}
