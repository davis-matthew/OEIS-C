/*
 * A325530  Difference sequence of A325440.
 * https://oeis.org/A325530
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A325440(n+1) - A325440(n); A325440 is built greedily by a
 *            sieve (least number not 2*a(m)-1 or 3*a(m)-1 for any earlier m)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static size_t *g_terms = NULL;
static size_t g_cnt = 0, g_tcap = 0;
static unsigned char *g_forbid = NULL;
static size_t g_fcap = 0;

static void g_grow_forbid(size_t need)
{
    if (g_fcap >= need) return;
    size_t nc = g_fcap ? g_fcap : 64;
    while (nc < need) nc <<= 1;
    unsigned char *t = (unsigned char *)realloc(g_forbid, nc);
    if (!t) abort();
    for (size_t i = g_fcap; i < nc; ++i) t[i] = 0;
    g_forbid = t;
    g_fcap = nc;
}

static void g_extend(size_t want)
{
    while (g_cnt < want) {
        size_t cand = g_cnt ? g_terms[g_cnt - 1] + 1 : 1;
        while (cand < g_fcap && g_forbid[cand]) ++cand;
        if (g_cnt == g_tcap) {
            size_t nc = g_tcap ? g_tcap * 2 : 64;
            size_t *t = (size_t *)realloc(g_terms, nc * sizeof(size_t));
            if (!t) abort();
            g_terms = t;
            g_tcap = nc;
        }
        g_terms[g_cnt++] = cand;
        g_grow_forbid(3 * cand + 1);
        g_forbid[2 * cand - 1] = 1;
        g_forbid[3 * cand - 1] = 1;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    g_extend((size_t)n + 1);
    return (seq_t)(g_terms[n] - g_terms[n - 1]);
}
