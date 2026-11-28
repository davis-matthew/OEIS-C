/*
 * A267110  If A051135(n) = 1, then a(n) = A004001(n) - 1, otherwise a(n) = n
 *          - A004001(n).
 * https://oeis.org/A267110
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A004001(n) - 1 if A051135(n) = 1, otherwise a(n) = n -
 *            A004001(n); A004001(k) = A004001(A004001(k-1)) +
 *            A004001(k-A004001(k-1)), A004001(1) = A004001(2) = 1; A051135(n)
 *            = number of times n occurs in A004001
 * Range:     u8 n <= 511, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *hc_t = NULL;   /* Hofstadter-Conway sequence, 1-indexed */
static uint64_t *hc_c = NULL;   /* hc_c[v] = occurrences of v */
static size_t hc_cap = 0;
static size_t hc_len = 0;
static uint64_t hc_max = 0;

static void hc_ensure(size_t need)
{
    if (hc_cap >= need) return;
    size_t nc = hc_cap ? hc_cap : 16;
    while (nc < need) nc *= 2;
    hc_t = (uint64_t *)realloc(hc_t, nc * sizeof(uint64_t));
    hc_c = (uint64_t *)realloc(hc_c, nc * sizeof(uint64_t));
    if (!hc_t || !hc_c) abort();
    for (size_t i = hc_cap; i < nc; i++) { hc_t[i] = 0; hc_c[i] = 0; }
    hc_cap = nc;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (hc_len == 0) {
        hc_ensure(16);
        hc_t[1] = 1; hc_t[2] = 1;
        hc_c[1] = 2;
        hc_len = 2;
        hc_max = 1;
    }
    while (hc_max <= m || hc_len < m) {
        size_t k = hc_len + 1;
        hc_ensure(k + 2);
        uint64_t p = hc_t[k - 1];
        uint64_t v = hc_t[p] + hc_t[k - p];
        hc_ensure((size_t)v + 2);
        hc_t[k] = v;
        hc_len = k;
        hc_c[v]++;
        if (v > hc_max) hc_max = v;
    }
    uint64_t h = hc_t[m];
    if (hc_c[m] == 1) return (seq_t)(h - 1);
    return (seq_t)(m - h);
}
