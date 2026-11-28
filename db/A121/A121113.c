/*
 * A121113  Edge-rooted tree-like octagonal systems (see the Cyvin et al.
 *          reference for precise definition).
 * https://oeis.org/A121113
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 6*Sum_{i=1..n-2} U(i)*U(n-1-i) for n >= 3, a(1) = a(2) =
 *            0, where U = A036758 with G(z) = z + 5z*G + 6z*G^2 + z*G^3,
 *            U(1)=1, U(2)=5, U(3)=31
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return 0;
    idx_t N = n - 2;                       /* need U(1..N) */
    seq_t *g = mem_new(seq_t, (size_t)(N + 2));
    seq_t *c2 = mem_new(seq_t, (size_t)(N + 2));
    seq_t *c3 = mem_new(seq_t, (size_t)(N + 2));
    g[1] = 1;
    for (idx_t m = 2; m <= N; ++m) {
        idx_t k = m - 1;
        seq_t s2 = 0;
        for (idx_t i = 1; i + 1 <= k; ++i) s2 += g[i] * g[k - i];
        c2[k] = s2;
        seq_t s3 = 0;
        for (idx_t i = 1; i + 2 <= k; ++i) s3 += g[i] * c2[k - i];
        c3[k] = s3;
        g[m] = 5 * g[k] + 6 * c2[k] + c3[k];
    }
    seq_t sum = 0;
    for (idx_t i = 1; i <= N; ++i) sum += g[i] * g[n - 1 - i];
    seq_t result = 6 * sum;
    mem_free(g);
    mem_free(c2);
    mem_free(c3);
    return result;
}
