/*
 * A166108  a(0)=0. For n >= 1, a(n) = (A084758(n+1)-A084758(n))/2.
 * https://oeis.org/A166108
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0; a(n) = (A084758(n+1)-A084758(n))/2 for n>=1, where
 *            A084758 is built by search: 3, then the least prime above the
 *            previous term whose difference is new
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 72 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t *g_half = NULL;   /* g_half[k] = (A(k+1)-A(k))/2, k>=1 */
static size_t g_cnt = 0, g_cap = 0;
static unsigned char *g_used = NULL;
static size_t g_used_cap = 0;
static uint64_t g_last = 3;       /* A084758(g_cnt+1) */

static bool a166108_isused(uint64_t h)
{
    return h < g_used_cap && g_used[h];
}

static void a166108_mark(uint64_t h)
{
    if (h >= g_used_cap) {
        size_t nc = g_used_cap ? g_used_cap : 1024;
        while (nc <= h) nc *= 2;
        g_used = (unsigned char *)realloc(g_used, nc);
        for (size_t i = g_used_cap; i < nc; i++) g_used[i] = 0;
        g_used_cap = nc;
    }
    g_used[h] = 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (g_cnt < (size_t)n) {
        uint64_t cand = g_last + 2;
        for (;; cand += 2) {
            uint64_t h = (cand - g_last) / 2;
            if (a166108_isused(h)) continue;
            if (is_prime((idx_t)cand)) break;
        }
        uint64_t h = (cand - g_last) / 2;
        a166108_mark(h);
        if (g_cnt >= g_cap) {
            g_cap = g_cap ? g_cap * 2 : 1024;
            g_half = (uint64_t *)realloc(g_half, g_cap * sizeof(uint64_t));
        }
        g_half[g_cnt++] = h;
        g_last = cand;
    }
    return (seq_t)g_half[n - 1];
}
