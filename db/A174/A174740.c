/*
 * A174740  Triangle read by rows, A027293 * an infinite lower triangular
 *          matrix with A147843 as the diagonal and the rest zeros.
 * https://oeis.org/A174740
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A147843(k) * A027293(n,k) = A147843(k) * A000041(n-k),
 *            1<=k<=n; A147843(k) = -k*A010815(k); read by rows
 * Range:     i8 n <= 78, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A174740_pent(uint64_t k)
{
    /* -k * A010815(k): A010815(k) = (-1)^j if k = j(3j+-1)/2 */
    uint64_t j;
    for (j = 1;; j++) {
        uint64_t g1 = j * (3 * j - 1) / 2;
        uint64_t g2 = j * (3 * j + 1) / 2;
        if (g1 > k) break;
        if (g1 == k || g2 == k) {
            seq_t v = (seq_t)k;
            return (j & 1) ? v : -v;
        }
    }
    return 0;
}

static seq_t A174740_part(uint64_t n)
{
    seq_t *p = mem_new(seq_t, (size_t)n + 1);
    seq_t res;
    uint64_t m, j;
    p[0] = 1;
    for (m = 1; m <= n; m++) {
        seq_t s = 0;
        for (j = 1;; j++) {
            uint64_t g1 = j * (3 * j - 1) / 2;
            uint64_t g2 = j * (3 * j + 1) / 2;
            if (g1 > m) break;
            if (j & 1) {
                s += p[m - g1];
                if (g2 <= m) s += p[m - g2];
            } else {
                s -= p[m - g1];
                if (g2 <= m) s -= p[m - g2];
            }
        }
        p[m] = s;
    }
    res = p[n];
    mem_free(p);
    return res;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t r = 1, start = 0, k;
    seq_t c;
    while (start + r < m) {
        start += r;
        r++;
    }
    k = m - start;
    c = A174740_pent(k);
    if (c == 0) return 0;
    return c * A174740_part(r - k);
}
