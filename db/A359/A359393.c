/*
 * A359393  a(n) is the number of times A025581(n-1) (runs of k..0) occur
 *          among terms a(1..n-1).
 * https://oeis.org/A359393
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = number of terms a(k), 1<=k<n, equal to A025581(n-1);
 *            A025581 = 0,1,0,2,1,0,3,2,1,0,...; computed by incremental
 *            simulation with a count table
 * Range:     u8 n <= 1948, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *g_terms = NULL;
static uint32_t *g_cnt = NULL;
static size_t g_cap = 0;
static idx_t g_m = 0;
static uint64_t g_row = 0, g_v = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if ((size_t)n + 2 > g_cap) {
        size_t nc = (size_t)n + 2;
        if (nc < g_cap * 2) nc = g_cap * 2;
        g_terms = (uint32_t *)realloc(g_terms, nc * sizeof(uint32_t));
        g_cnt = (uint32_t *)realloc(g_cnt, nc * sizeof(uint32_t));
        memset(g_terms + g_cap, 0, (nc - g_cap) * sizeof(uint32_t));
        memset(g_cnt + g_cap, 0, (nc - g_cap) * sizeof(uint32_t));
        g_cap = nc;
    }
    while (g_m < n) {
        uint32_t t = g_cnt[g_v];
        g_m++;
        g_terms[g_m] = t;
        g_cnt[t]++;
        if (g_v == 0) {
            g_row++;
            g_v = g_row;
        } else {
            g_v--;
        }
    }
    return (seq_t)g_terms[n];
}
