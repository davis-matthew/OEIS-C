/*
 * A157644  Indices of 3's in A090822.
 * https://oeis.org/A157644
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th 3 in Gijswijt's sequence A090822
 *            (computed by direct generation with incremental run-length
 *            tracking)
 * Range:     u8 n <= 42, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned char *g_s = NULL;      /* Gijswijt terms, 0-based */
static uint32_t *g_run = NULL;         /* g_run[k]: run of matches s[j]==s[j-k] ending at last term */
static uint64_t *g_pos = NULL;         /* 1-based indices of 3's */
static size_t g_len = 0, g_cap = 0;
static size_t g_npos = 0, g_poscap = 0;

static void gij_grow(void)
{
    size_t nc = g_cap ? g_cap * 2 : 1024;
    g_s = (unsigned char *)realloc(g_s, nc);
    g_run = (uint32_t *)realloc(g_run, (nc + 1) * sizeof(uint32_t));
    for (size_t i = g_cap + (g_cap ? 1 : 0); i <= nc; i++) g_run[i] = 0;
    g_cap = nc;
}

static void gij_step(void)
{
    if (g_len == 0) {
        if (g_cap == 0) gij_grow();
        g_s[0] = 1;
        g_len = 1;
        return;
    }
    size_t m = g_len;
    if (m + 1 > g_cap) gij_grow();
    uint64_t best = 1;
    for (size_t k = 1; k <= m; k++) {
        if ((uint64_t)g_run[k] >= (uint64_t)k * best)
            best = (uint64_t)g_run[k] / k + 1;
    }
    unsigned char x = (unsigned char)best;
    g_s[m] = x;
    const unsigned char *s = g_s;
    uint32_t *run = g_run;
    for (size_t k = 1; k <= m; k++) {
        uint32_t eq = (uint32_t)0 - (uint32_t)(x == s[m - k]);
        run[k] = (run[k] + 1) & eq;
    }
    g_len = m + 1;
    if (x == 3) {
        if (g_npos == g_poscap) {
            g_poscap = g_poscap ? g_poscap * 2 : 1024;
            g_pos = (uint64_t *)realloc(g_pos, g_poscap * sizeof(uint64_t));
        }
        g_pos[g_npos++] = (uint64_t)(m + 1);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (g_npos < (size_t)n) gij_step();
    return (seq_t)g_pos[n - 1];
}
