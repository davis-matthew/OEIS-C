/*
 * A026365  Sum of the numbers between the two n's in A026362.
 * https://oeis.org/A026365
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of terms of A026362 strictly between its two
 *            occurrences of n; computed by generating A026362 with prefix
 *            sums
 * Range:     u8 n <= 8, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t *g_reuse = NULL;
static uint64_t *g_fpos = NULL;
static seq_t *g_pre = NULL;
static size_t g_cap = 0;
static size_t g_len = 0;
static uint64_t g_next = 0;

static void g_ensure(size_t need)
{
    if (need < g_cap) return;
    size_t nc = g_cap * 2;
    if (nc < need + 1) nc = need + 1;
    if (nc < 64) nc = 64;
    uint64_t *r = (uint64_t *)realloc(g_reuse, nc * sizeof(uint64_t));
    if (!r) abort();
    g_reuse = r;
    uint64_t *f = (uint64_t *)realloc(g_fpos, nc * sizeof(uint64_t));
    if (!f) abort();
    g_fpos = f;
    seq_t *p = mem_resize(seq_t, g_pre, nc);
    if (!p) abort();
    g_pre = p;
    for (size_t k = g_cap; k < nc; k++) {
        g_reuse[k] = 0;
        g_fpos[k] = 0;
    }
    mem_set(g_pre + g_cap, 0, (nc - g_cap) * sizeof(seq_t));
    g_cap = nc;
}

static void g_step(void)
{
    size_t i = g_len + 1;
    g_ensure(i);
    uint64_t val;
    if (g_reuse[i] != 0) {
        val = g_reuse[i];
    } else {
        val = ++g_next;
        g_fpos[val] = (uint64_t)i;
        size_t target = (size_t)val + 2 * i - 1;
        g_ensure(target);
        if (g_reuse[target] == 0) g_reuse[target] = val;
    }
    g_pre[i] = g_pre[i - 1] + (seq_t)val;
    g_len = i;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    g_ensure(1);
    while (g_next < (uint64_t)n) g_step();
    size_t p = (size_t)g_fpos[n];
    size_t q = (size_t)n + 2 * p - 1;
    while (g_len < q) g_step();
    return g_pre[q - 1] - g_pre[p];
}
