/*
 * A173601  Greatest inverse of A071542, i.e., a(n) = maximal i such that
 *          A071542(i) = n.
 * https://oeis.org/A173601
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max i with A071542(i) = n; A071542(0)=0,
 *            A071542(i)=1+A071542(i-popcount(i)); computed by incremental
 *            sieve (A071542 is nondecreasing)
 * Range:     u8 n <= 68, u16 n <= 8727, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *g_f = NULL;     /* A071542 values */
static uint64_t *g_last = NULL;  /* g_last[v] = greatest i so far with f(i)=v */
static uint64_t g_cur = 0;       /* next index to compute */
static uint64_t g_cap = 0;
static uint32_t g_maxf = 0;

static void A173601_grow(uint64_t need) {
    if (need <= g_cap) return;
    uint64_t nc = g_cap ? g_cap : 1024;
    while (nc < need) nc <<= 1;
    g_f = (uint32_t *)realloc(g_f, nc * sizeof(uint32_t));
    g_last = (uint64_t *)realloc(g_last, nc * sizeof(uint64_t));
    if (!g_f || !g_last) abort();
    g_cap = nc;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    if (g_cur == 0) {
        A173601_grow(1024);
        g_f[0] = 0;
        g_last[0] = 0;
        g_cur = 1;
        g_maxf = 0;
    }
    while (g_maxf <= N) {
        A173601_grow(g_cur + 1);
        uint64_t i = g_cur;
        uint32_t v = g_f[i - (uint64_t)__builtin_popcountll(i)] + 1;
        g_f[i] = v;
        g_last[v] = i;
        if (v > g_maxf) g_maxf = v;
        g_cur++;
    }
    return (seq_t)g_last[N];
}
