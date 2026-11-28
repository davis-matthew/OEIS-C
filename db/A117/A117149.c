/*
 * A117149  Trajectory of 4 under map k -> A094077(k).
 * https://oeis.org/A117149
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 4, a(n) = A094077(a(n-1)), where A094077(1) = 1 and, for
 *            k > 1, A094077(k) = A094077(k-1) + k if k is even, else the
 *            smallest positive integer not yet used
 * Range:     u8 n <= 16, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *g_A = NULL;
static size_t g_Alen = 0, g_Acap = 0;
static unsigned char *g_used = NULL;
static size_t g_ucap = 0;
static uint64_t g_next = 1;

static void g_use_cap(uint64_t v)
{
    if (g_ucap > v) return;
    size_t nc = g_ucap ? g_ucap : 1024;
    while (nc <= v) nc <<= 1;
    unsigned char *t = (unsigned char *)realloc(g_used, nc);
    if (!t) abort();
    memset(t + g_ucap, 0, nc - g_ucap);
    g_used = t;
    g_ucap = nc;
}

static void g_mark(uint64_t v)
{
    g_use_cap(v);
    g_used[v] = 1;
    for (;;) {
        g_use_cap(g_next);
        if (!g_used[g_next]) break;
        ++g_next;
    }
}

static uint64_t g_A094077(uint64_t k)
{
    if (k > g_Alen) {
        if (g_Acap < k) {
            size_t nc = g_Acap ? g_Acap : 1024;
            while (nc < k) nc <<= 1;
            uint64_t *t = (uint64_t *)realloc(g_A, nc * sizeof(uint64_t));
            if (!t) abort();
            g_A = t;
            g_Acap = nc;
        }
        for (uint64_t i = g_Alen + 1; i <= k; ++i) {
            uint64_t v;
            if (i == 1) v = 1;
            else if ((i & 1) == 0) v = g_A[i - 2] + i;
            else v = g_next;
            g_A[i - 1] = v;
            g_mark(v);
        }
        g_Alen = (size_t)k;
    }
    return g_A[k - 1];
}

static uint64_t *g_T = NULL;
static size_t g_Tlen = 0, g_Tcap = 0;

seq_t a(idx_t n)
{
    if (g_Tlen == 0) {
        g_Tcap = 64;
        g_T = (uint64_t *)malloc(g_Tcap * sizeof(uint64_t));
        if (!g_T) abort();
        g_T[0] = 4;
        g_Tlen = 1;
    }
    while (g_Tlen <= (size_t)n) {
        if (g_Tlen >= g_Tcap) {
            g_Tcap <<= 1;
            uint64_t *t = (uint64_t *)realloc(g_T, g_Tcap * sizeof(uint64_t));
            if (!t) abort();
            g_T = t;
        }
        g_T[g_Tlen] = g_A094077(g_T[g_Tlen - 1]);
        ++g_Tlen;
    }
    return (seq_t)g_T[n];
}
