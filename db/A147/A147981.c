/*
 * A147981  a(n) = A147952(A004001(n)).
 * https://oeis.org/A147981
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A147952(A004001(n)), with A004001(0) := 0. A004001: h(n)
 *            = h(h(n-1)) + h(n-h(n-1)), h(1) = h(2) = 1. A147952: g(0)=0,
 *            g(1)=g(2)=1, g(n) = g(g(n-2)) + r(n), where r(n) =
 *            g(g(floor(n/3))) for n ≡ 0,1 (mod 3) and g(n - g(floor(n/3)))
 *            for n ≡ 2 (mod 3)
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 101 terms through n = 100 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    /* A004001(n) by direct recurrence */
    seq_t *h = mem_new(seq_t, (n + 3));
    h[1] = (seq_t)1;
    h[2] = (seq_t)1;
    for (idx_t i = 3; i <= n; ++i) {
        idx_t p = (idx_t)h[i - 1];
        h[i] = h[p] + h[i - p];
    }
    idx_t m = (idx_t)h[n];
    mem_free(h);

    /* A147952(m) */
    if (m == 0) return (seq_t)0;
    if (m <= 2) return (seq_t)1;

    seq_t *g = mem_new(seq_t, (m + 1));
    g[0] = (seq_t)0;
    g[1] = (seq_t)1;
    g[2] = (seq_t)1;
    for (idx_t i = 3; i <= m; ++i) {
        seq_t r;
        idx_t k = i % 3;
        if (k == 0) {
            r = g[(idx_t)g[i / 3]];
        } else if (k == 1) {
            r = g[(idx_t)g[(i - 1) / 3]];
        } else {
            r = g[i - (idx_t)g[(i - 2) / 3]];
        }
        g[i] = g[(idx_t)g[i - 2]] + r;
    }
    seq_t result = g[m];
    mem_free(g);
    return result;
}
