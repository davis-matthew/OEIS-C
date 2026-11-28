/*
 * A286294  Leading column of right triangle in A274650.
 * https://oeis.org/A286294
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A274650(n,0); computed by building the A274650 triangle
 *            row by row (least value absent from the row, column, diagonal
 *            and antidiagonal) and returning the first entry of row n
 * Range:     u8 n <= 254, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static int g_cap = 0, g_built = 0, g_V = 0;
static unsigned char *g_col = 0, *g_dg = 0, *g_an = 0, *g_rw = 0;
static int *g_first = 0;

static void A286294_build_to(int n)
{
    if (n >= g_cap) {
        int cap = g_cap ? g_cap : 512;
        while (cap <= n) cap *= 2;
        free(g_col); free(g_dg); free(g_an); free(g_rw); free(g_first);
        g_cap = cap;
        g_V = 4 * cap + 8;
        size_t V = (size_t)g_V;
        g_col = (unsigned char *)calloc((size_t)cap * V, 1);
        g_dg = (unsigned char *)calloc((size_t)(2 * cap) * V, 1);
        g_an = (unsigned char *)calloc((size_t)(2 * cap) * V, 1);
        g_rw = (unsigned char *)calloc(V, 1);
        g_first = (int *)calloc((size_t)cap, sizeof(int));
        g_built = 0;
        if (!g_col || !g_dg || !g_an || !g_rw || !g_first) abort();
    }
    size_t V = (size_t)g_V;
    int R = g_cap;
    while (g_built <= n) {
        int r = g_built;
        memset(g_rw, 0, V);
        for (int k = 0; k <= r; ++k) {
            unsigned char *c = g_col + (size_t)k * V;
            unsigned char *d = g_dg + (size_t)(r - k + R - 1) * V;
            unsigned char *a = g_an + (size_t)(r + k) * V;
            int v = 0;
            while (g_rw[v] || c[v] || d[v] || a[v]) ++v;
            g_rw[v] = 1; c[v] = 1; d[v] = 1; a[v] = 1;
            if (k == 0) g_first[r] = v;
        }
        g_built++;
    }
}

seq_t a(idx_t n)
{
    int m = (int)n;
    A286294_build_to(m);
    return (seq_t)g_first[m];
}
