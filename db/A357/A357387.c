/*
 * A357387  Starts of record-length runs of consecutive positive integers with
 *          the same value of A071626.
 * https://oeis.org/A357387
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = start of the n-th record-length run of consecutive m with
 *            equal A071626(m); computed by incremental sieve of exponents of
 *            m! and run scan
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *g_spf = NULL;
static uint32_t *g_ex = NULL;
static uint32_t *g_cnt = NULL;
static size_t g_cap = 0;
static uint64_t g_next = 1;
static uint64_t g_distinct = 0;

static bool g_have_run = false;
static uint64_t g_run_start = 0, g_run_val = 0, g_run_len = 0, g_best = 0;

static idx_t *g_terms = NULL;
static size_t g_nterms = 0, g_termcap = 0;

static void A357387_grow(size_t newcap)
{
    g_ex = (uint32_t *)realloc(g_ex, (newcap + 2) * sizeof(uint32_t));
    g_cnt = (uint32_t *)realloc(g_cnt, (newcap + 2) * sizeof(uint32_t));
    free(g_spf);
    g_spf = (uint32_t *)calloc(newcap + 2, sizeof(uint32_t));
    if (!g_ex || !g_cnt || !g_spf) exit(EXIT_FAILURE);
    for (size_t i = g_cap + 1; i <= newcap + 1; ++i) { g_ex[i] = 0; g_cnt[i] = 0; }
    if (g_cap == 0) { g_ex[0] = 0; g_cnt[0] = 0; }
    for (size_t i = 2; i <= newcap; ++i)
        if (g_spf[i] == 0)
            for (size_t j = i; j <= newcap; j += i)
                if (g_spf[j] == 0) g_spf[j] = (uint32_t)i;
    g_cap = newcap;
}

static void A357387_step(void)
{
    uint64_t m = g_next++;
    if (m > g_cap) A357387_grow(g_cap ? g_cap * 2 : (size_t)1 << 16);
    uint64_t x = m;
    while (x > 1) {
        uint32_t p = g_spf[x];
        uint32_t v = 0;
        while (x % p == 0) { x /= p; ++v; }
        uint32_t old = g_ex[p];
        if (old > 0) { if (--g_cnt[old] == 0) --g_distinct; }
        uint32_t nw = old + v;
        if (g_cnt[nw]++ == 0) ++g_distinct;
        g_ex[p] = nw;
    }
    uint64_t d = g_distinct;
    if (g_have_run && d == g_run_val) {
        ++g_run_len;
    } else {
        if (g_have_run && g_run_len > g_best) {
            g_best = g_run_len;
            if (g_nterms == g_termcap) {
                g_termcap = g_termcap ? g_termcap * 2 : 64;
                g_terms = (idx_t *)realloc(g_terms, g_termcap * sizeof(idx_t));
                if (!g_terms) exit(EXIT_FAILURE);
            }
            g_terms[g_nterms++] = (idx_t)g_run_start;
        }
        g_have_run = true;
        g_run_start = m;
        g_run_val = d;
        g_run_len = 1;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (g_nterms < (size_t)n) A357387_step();
    return (seq_t)g_terms[n - 1];
}
