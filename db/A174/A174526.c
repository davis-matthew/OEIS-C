/*
 * A174526  Triangle t(n,m) = 2*A022166(n,m)-binomial(n,m), read by rows,
 *          0<=m<=n.
 * https://oeis.org/A174526
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = 2*A022166(r,k) - binomial(r,k), where r*(r+1)/2
 *            <= n < (r+1)*(r+2)/2 and k = n - r*(r+1)/2. A022166(r,k) is the
 *            Gaussian binomial [r,k]_2, computed by [i,j] = [i-1,j-1] +
 *            2^j*[i-1,j]
 * Range:     u8 n <= 16, u16 n <= 38, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *g = mem_new(seq_t, r + 2);
    seq_t *b = mem_new(seq_t, r + 2);
    seq_t *p = mem_new(seq_t, r + 2);
    idx_t i, j;

    p[0] = 1;
    for (j = 1; j <= r + 1; j++) p[j] = p[j - 1] * 2;

    g[0] = 1;
    b[0] = 1;
    for (i = 1; i <= r; i++) {
        g[i] = 1;
        b[i] = 1;
        for (j = i - 1; j >= 1; j--) {
            g[j] = g[j - 1] + p[j] * g[j];
            b[j] = b[j] + b[j - 1];
        }
    }

    seq_t res = g[k] * 2 - b[k];
    mem_free(g);
    mem_free(b);
    mem_free(p);
    return res;
}
