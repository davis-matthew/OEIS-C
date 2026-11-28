/*
 * A132678  Indices of 1's in A096535.
 * https://oeis.org/A132678
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m (0-based) of the n-th 1 in A096535, where
 *            A096535(0)=A096535(1)=1, A096535(m)=(A096535(m-1)+A096535(m-2))
 *            mod m; found by incremental scan
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t *g_terms = NULL;
static idx_t g_cnt = 0, g_cap = 0;
static idx_t g_k = 0;
static uint64_t g_x1 = 1, g_x2 = 1;
static int g_init = 0;

static void g_add(idx_t v)
{
    if (g_cnt == g_cap) {
        idx_t nc = g_cap ? g_cap * 2 : 64;
        idx_t *p = (idx_t *)realloc(g_terms, (size_t)nc * sizeof(idx_t));
        if (!p) return;
        g_terms = p;
        g_cap = nc;
    }
    g_terms[g_cnt++] = v;
}

seq_t a(idx_t n)
{
    if (!g_init) {
        g_init = 1;
        g_add(0);
        g_add(1);
        g_k = 2;
        g_x1 = 1; /* A096535(k-1) */
        g_x2 = 1; /* A096535(k-2) */
    }
    if (n == 0) return (seq_t)0;
    while (g_cnt < n) {
        uint64_t s = g_x1 + g_x2;
        uint64_t k = (uint64_t)g_k;
        if (s >= k) s -= k; /* sum < 2k, so one subtraction suffices */
        g_x2 = g_x1;
        g_x1 = s;
        if (s == 1) g_add(g_k);
        g_k++;
    }
    return (seq_t)g_terms[n - 1];
}
