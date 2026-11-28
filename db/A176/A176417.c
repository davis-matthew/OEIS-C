/*
 * A176417  Triangle read by rows: T(n,k) = A022166(n,k)*n!/binomial(n,k) + 1
 *          - n!.
 * https://oeis.org/A176417
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A022166(n,k)*n!/binomial(n,k) + 1 - n!, where
 *            n!/binomial(n,k) = k!*(n-k)!; A022166(n,k) is the Gaussian
 *            binomial [n,k]_2, via the recurrence G(i,j) = G(i-1,j-1) +
 *            2^j*G(i-1,j); triangle read by rows
 * Range:     u8 n <= 15, u16 n <= 28, u32 n <= 48, u64 n <= 96, u128 n <= 197,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *g = mem_new(seq_t, r + 2);
    g[0] = (seq_t)1;
    for (idx_t i = 1; i <= r; ++i) {
        g[i] = (seq_t)1;
        for (idx_t j = i - 1; j >= 1; --j) {
            g[j] = g[j - 1] + ((seq_t)1 << j) * g[j];
        }
    }
    seq_t G = g[k];
    mem_free(g);

    seq_t fk = (seq_t)1, fnk = (seq_t)1, fn = (seq_t)1;
    for (idx_t i = 2; i <= r; ++i) {
        fn = fn * (seq_t)i;
        if (i <= k) fk = fk * (seq_t)i;
        if (i <= r - k) fnk = fnk * (seq_t)i;
    }
    return G * (fk * fnk) + (seq_t)1 - fn;
}
