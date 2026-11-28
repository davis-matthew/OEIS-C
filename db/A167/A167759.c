/*
 * A167759  Numbers k such that d(k) is an isolated number (A167706).
 * https://oeis.org/A167759
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with d(k) in A167706 (isolated: isolated primes
 *            and averages of twin primes); computed by a divisor-count sieve
 *            with doubling bound
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static idx_t *g_terms = NULL;
static size_t g_len = 0;

static bool A167759_isp(uint64_t m)
{
    uint64_t p;
    if (m < 2) return false;
    for (p = 2; p * p <= m; p++)
        if (m % p == 0) return false;
    return true;
}

static bool A167759_iso(uint64_t m)
{
    if (m < 2) return false;
    if (A167759_isp(m)) {
        if (m > 2 && A167759_isp(m - 2)) return false;
        if (A167759_isp(m + 2)) return false;
        return true;
    }
    return A167759_isp(m - 1) && A167759_isp(m + 1);
}

static void A167759_build(size_t bound)
{
    size_t i, j, len = 0;
    uint32_t *d = (uint32_t *)calloc(bound + 1, sizeof(uint32_t));
    idx_t *t = (idx_t *)malloc((bound + 1) * sizeof(idx_t));
    uint8_t *flag;
    size_t maxd = 0;
    if (!d || !t) { free(d); free(t); return; }
    for (i = 1; i <= bound; i++)
        for (j = i; j <= bound; j += i) d[j]++;
    for (i = 1; i <= bound; i++) if (d[i] > maxd) maxd = d[i];
    flag = (uint8_t *)calloc(maxd + 1, 1);
    if (!flag) { free(d); free(t); return; }
    for (i = 1; i <= maxd; i++) flag[i] = A167759_iso(i) ? 1 : 0;
    for (i = 1; i <= bound; i++)
        if (flag[d[i]]) t[len++] = (idx_t)i;
    free(flag);
    free(d);
    free(g_terms);
    g_terms = t;
    g_len = len;
}

seq_t a(idx_t n)
{
    size_t bound = 256;
    if (n == 0) return (seq_t)0;
    while (g_len < (size_t)n) {
        if (g_terms) bound = (size_t)(g_len ? 1 : 0) + bound;
        size_t b = bound;
        while (1) {
            A167759_build(b);
            if (g_len >= (size_t)n || !g_terms) break;
            b *= 2;
        }
        bound = b;
        if (!g_terms) return (seq_t)0;
    }
    return (seq_t)g_terms[n - 1];
}
