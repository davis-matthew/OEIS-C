/*
 * A188163  Smallest m such that A004001(m) = n.
 * https://oeis.org/A188163
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A004001(m) = n, where A004001(k) =
 *            A004001(A004001(k-1)) + A004001(k-A004001(k-1)), A004001(1) =
 *            A004001(2) = 1; computed by generating A004001 and recording
 *            first occurrences
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *hc_h = NULL;
static uint64_t *hc_first = NULL;
static size_t hc_cap = 0;
static size_t hc_len = 0;
static uint64_t hc_max = 0;

static void hc_grow(size_t need)
{
    if (hc_cap >= need) return;
    size_t nc = hc_cap ? hc_cap : 16;
    while (nc < need) nc *= 2;
    hc_h = (uint32_t *)realloc(hc_h, nc * sizeof(uint32_t));
    hc_first = (uint64_t *)realloc(hc_first, nc * sizeof(uint64_t));
    if (!hc_h || !hc_first) abort();
    for (size_t i = hc_cap; i < nc; i++) { hc_h[i] = 0; hc_first[i] = 0; }
    hc_cap = nc;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    if (hc_len == 0) {
        hc_grow(16);
        hc_h[1] = 1; hc_h[2] = 1;
        hc_first[1] = 1;
        hc_len = 2;
        hc_max = 1;
    }
    while (hc_max < (uint64_t)n) {
        size_t k = hc_len + 1;
        hc_grow(k + 2);
        size_t p = hc_h[k - 1];
        uint32_t v = hc_h[p] + hc_h[k - p];
        hc_h[k] = v;
        hc_len = k;
        if ((uint64_t)v > hc_max) {
            hc_max = v;
            hc_first[v] = k;
        }
    }
    return (seq_t)hc_first[n];
}
