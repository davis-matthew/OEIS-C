/*
 * A130858  Smallest k such that A061762(k) = n.
 * https://oeis.org/A130858
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k with digitsum(k) + digitproduct(k) = n
 *            (A061762(k) = n); computed by a search over digit multisets:
 *            nonzero-digit candidates (multisets of 2..9 with product <= n,
 *            padded with 1s) plus the shortest zero-containing digit string
 *            with digit sum n
 * Range:     u8 n <= 21, u16 n <= 116, u32 n <= 173, u64 n <= 488,
 *            u128 n <= 958, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static long long g_n;
static int g_cnt[10];
static char *g_best;
static long long g_bestlen;
static char *g_tmp;

static void consider(long long len)
{
    if (g_bestlen >= 0) {
        if (len > g_bestlen) return;
        if (len == g_bestlen && memcmp(g_tmp, g_best, (size_t)len) >= 0) return;
    }
    memcpy(g_best, g_tmp, (size_t)len);
    g_bestlen = len;
}

static void dfs(int d, long long P, long long s, long long c)
{
    if (d > 9) {
        long long m = g_n - P - s;
        if (m < 0) return;
        long long len = m + c;
        if (len < 1) return;
        if (g_bestlen >= 0 && len > g_bestlen) return;
        long long pos = 0;
        long long i;
        for (i = 0; i < m; i++) g_tmp[pos++] = 1;
        int e, j;
        for (e = 2; e <= 9; e++)
            for (j = 0; j < g_cnt[e]; j++) g_tmp[pos++] = (char)e;
        consider(len);
        return;
    }
    long long p = P;
    int k = 0;
    while (1) {
        g_cnt[d] = k;
        dfs(d + 1, p, s + (long long)k * d, c + k);
        if (p * d > g_n) break;
        p *= d;
        k++;
    }
    g_cnt[d] = 0;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    g_n = (long long)n;
    g_bestlen = -1;
    long long cap = g_n + 40;
    g_best = (char *)malloc((size_t)cap);
    g_tmp = (char *)malloc((size_t)cap);
    memset(g_cnt, 0, sizeof(g_cnt));

    /* zero-containing candidate */
    {
        long long L = (g_n + 8) / 9 + 1;
        if (L < 2) L = 2;
        long long r = g_n;
        int z = 0;
        long long i;
        for (i = 0; i < L; i++) {
            long long rem = L - 1 - i;
            int d;
            for (d = (i == 0 ? 1 : 0); d <= 9; d++) {
                if (r - d < 0) break;
                int z2 = z || d == 0;
                long long slots = rem - (z2 ? 0 : 1);
                if (slots < 0) continue;
                if (r - d <= 9 * slots) break;
            }
            g_tmp[i] = (char)d;
            r -= d;
            if (d == 0) z = 1;
        }
        consider(L);
    }

    dfs(2, 1, 0, 0);

    seq_t k = 0;
    long long i;
    for (i = 0; i < g_bestlen; i++) {
        k = k * 10 + (seq_t)(int)g_best[i];
    }
    free(g_best);
    free(g_tmp);
    return k;
}
