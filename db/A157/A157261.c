/*
 * A157261  A run-length encoding of blocks of 2 in A090822.
 * https://oeis.org/A157261
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of consecutive blocks of three 2's in A090822
 *            between successive isolated 2's (clusters with at least one
 *            block). Computed by generating Gijswijt's sequence
 *            incrementally, tracking trailing-match counts for each period
 * Range:     u8 n <= 1727, u16 n <= 1727, u32 n <= 1727, u64 n <= 1727,
 *            u128 n <= 1727, big any n
 * Validated: full, pass, 1727 terms through n = 1727 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static uint32_t *g_s = NULL;      /* Gijswijt terms, 0-based */
static uint32_t *g_L = NULL;      /* g_L[p] = trailing positions i with s[i]==s[i-p] */
static size_t g_len = 0, g_cap = 0;
static uint32_t g_next = 1;       /* next term to append */
static bool g_init = false;

static uint32_t *g_cl = NULL;     /* cluster sizes */
static size_t g_ncl = 0, g_clcap = 0;
static uint32_t g_run = 0, g_blocks = 0;

static void A157261_process(uint32_t x)
{
    if (x == 2) { g_run++; return; }
    if (g_run == 1) {
        if (g_blocks > 0) {
            if (g_ncl == g_clcap) {
                g_clcap = g_clcap ? g_clcap * 2 : 64;
                g_cl = (uint32_t *)realloc(g_cl, g_clcap * sizeof(uint32_t));
            }
            g_cl[g_ncl++] = g_blocks;
            g_blocks = 0;
        }
    } else if (g_run == 3) {
        g_blocks++;
    }
    g_run = 0;
}

static void A157261_step(void)
{
    if (!g_init) {
        g_cap = 1024;
        g_s = (uint32_t *)malloc(g_cap * sizeof(uint32_t));
        g_L = (uint32_t *)malloc((g_cap + 2) * sizeof(uint32_t));
        g_s[0] = 1;
        g_L[1] = 0;
        g_len = 1;
        g_next = 1;
        g_init = true;
        A157261_process(1);
    }
    if (g_len + 2 >= g_cap) {
        g_cap *= 2;
        g_s = (uint32_t *)realloc(g_s, g_cap * sizeof(uint32_t));
        g_L = (uint32_t *)realloc(g_L, (g_cap + 2) * sizeof(uint32_t));
    }
    size_t len = g_len;
    uint32_t x = g_next;
    g_s[len] = x;
    uint32_t best = 1;
    for (size_t p = 1; p <= len; p++) {
        if (g_s[len - p] == x) {
            uint32_t l = ++g_L[p];
            if ((uint64_t)l >= (uint64_t)p * best)
                best = (uint32_t)(l / p) + 1;
        } else {
            g_L[p] = 0;
        }
    }
    g_L[len + 1] = 0;
    g_len = len + 1;
    g_next = best;
    A157261_process(x);
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!g_init) A157261_step();
    while (g_ncl < (size_t)n)
        A157261_step();
    return (seq_t)g_cl[n - 1];
}
