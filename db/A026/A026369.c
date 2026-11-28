/*
 * A026369  a(n) = sum of the numbers between the two n's in A026366.
 * https://oeis.org/A026369
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of A026366(k) for p < k < n+2p, where p is the
 *            position of the first n in A026366 (second n at position n+2p);
 *            computed by generating A026366 directly
 * Range:     u8 n <= 8, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static size_t *g_terms = NULL;   /* g_terms[k-1] = A026366(k) */
static size_t g_terms_cap = 0, g_len = 0;
static size_t *g_first = NULL;   /* g_first[v] = first position of v */
static size_t g_first_cap = 0;
static size_t *g_dup = NULL;     /* g_dup[pos] = scheduled value at pos */
static size_t g_dup_cap = 0;
static size_t g_max = 0;

static size_t *A026369_grow(size_t *p, size_t *cap, size_t need)
{
    if (need < *cap) return p;
    size_t nc = *cap ? *cap : 64;
    while (nc <= need) nc *= 2;
    size_t *q = (size_t *)realloc(p, nc * sizeof(size_t));
    if (!q) abort();
    for (size_t i = *cap; i < nc; i++) q[i] = 0;
    *cap = nc;
    return q;
}

static void A026369_extend_one(void)
{
    size_t m = g_len + 1;
    size_t val;
    g_dup = A026369_grow(g_dup, &g_dup_cap, m);
    if (g_dup[m] != 0) {
        val = g_dup[m];
    } else {
        val = ++g_max;
        g_first = A026369_grow(g_first, &g_first_cap, val);
        g_first[val] = m;
        g_dup = A026369_grow(g_dup, &g_dup_cap, val + 2 * m);
        g_dup[val + 2 * m] = val;
    }
    g_terms = A026369_grow(g_terms, &g_terms_cap, m);
    g_terms[m - 1] = val;
    g_len = m;
}

seq_t a(idx_t n)
{
    size_t nn = (size_t)n;
    while (g_max < nn) A026369_extend_one();
    size_t p = g_first[nn];
    size_t target = nn + 2 * p;
    while (g_len < target) A026369_extend_one();
    seq_t s = 0;
    for (size_t k = p + 1; k < target; k++) s += (seq_t)g_terms[k - 1];
    return s;
}
