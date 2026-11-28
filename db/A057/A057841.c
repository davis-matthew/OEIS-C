/*
 * A057841  a(n) = 2^A057838(n) corresponding to extremal cases of A055079.
 * https://oeis.org/A057841
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^A057838(n), where A057838 lists m with A055079(m) =
 *            2^m. Computed by an enumeration of exponent patterns: m is kept
 *            iff no pattern with d(k)-omega(k) = m has k < 2^m (compared via
 *            log2 sums)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 17 terms through n = 17 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static unsigned char *g_bad;
static int g_M;
static double g_lg[40];
static int g_np;

static void A057841_dfs(int pi, int last_exp, long long dprod, int depth, double cost)
{
    for (int e = 1; e <= last_exp; ++e) {
        long long nd = dprod * (e + 1);
        long long nn = nd - (depth + 1);
        if (nn > g_M) break;
        double c = cost + (double)e * g_lg[pi];
        if (c >= (double)g_M) break;
        if (c < (double)nn - 1e-9) g_bad[nn] = 1;
        if (pi + 1 < g_np)
            A057841_dfs(pi + 1, e, nd, depth + 1, c);
    }
}

static unsigned *g_terms = 0;
static size_t g_cnt = 0;
static int g_done_M = 0;

static void A057841_build(int M)
{
    int ps[40], k = 0;
    for (int x = 2; k < 40; ++x) {
        bool p = true;
        for (int d = 2; d * d <= x; ++d) if (x % d == 0) { p = false; break; }
        if (p) ps[k++] = x;
    }
    g_np = 40;
    for (int i = 0; i < 40; ++i) g_lg[i] = log((double)ps[i]) / log(2.0);
    g_M = M;
    g_bad = (unsigned char *)calloc((size_t)M + 2, 1);
    g_bad[1] = 1;
    A057841_dfs(0, M, 1, 0, 0.0);
    free(g_terms);
    g_terms = (unsigned *)malloc(sizeof(unsigned) * ((size_t)M + 2));
    g_cnt = 0;
    for (int m = 1; m <= M; ++m)
        if (!g_bad[m]) g_terms[g_cnt++] = (unsigned)m;
    free(g_bad);
    g_bad = 0;
    g_done_M = M;
}

seq_t a(idx_t n)
{
    if (g_done_M == 0) A057841_build(64);
    while (g_cnt < (size_t)n && g_done_M < (1 << 22))
        A057841_build(g_done_M * 2);
    unsigned m = g_terms[n - 1];
    seq_t r = 1;
    for (unsigned i = 0; i < m; ++i) r *= 2;
    return r;
}
