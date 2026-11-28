/*
 * A084032  Row sums of triangle A084029.
 * https://oeis.org/A084032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn, easy
 * Formula:   a(n) = sum of the first n n-digit multiples of n with digit sum
 *            n (0 if fewer); computed by a digit-DP feasibility table plus
 *            ordered DFS search
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 9, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static unsigned char *g_feas;
static unsigned g_n;
static unsigned *g_pw;
static unsigned g_found;
static unsigned g_need;

static inline size_t fidx(unsigned p, unsigned s, unsigned r)
{
    return ((size_t)p * (g_n + 1) + s) * g_n + r;
}

static void A084032_dfs(unsigned p, unsigned s, unsigned r, seq_t val, seq_t *total)
{
    if (p == 0) {
        *total += val;
        g_found++;
        return;
    }
    unsigned d0 = (p == g_n) ? 1 : 0;
    for (unsigned d = d0; d <= 9 && g_found < g_need; d++) {
        if (d > s) break;
        unsigned s2 = s - d;
        unsigned sub = (unsigned)(((unsigned long long)d * g_pw[p - 1]) % g_n);
        unsigned r2 = (r + g_n - sub) % g_n;
        if (!g_feas[fidx(p - 1, s2, r2)]) continue;
        A084032_dfs(p - 1, s2, r2, val * 10 + (seq_t)d, total);
    }
}

seq_t a(idx_t n_)
{
    unsigned n = (unsigned)n_;
    seq_t total = 0;
    if (n == 0) return total;
    g_n = n;
    g_need = n;
    g_found = 0;
    g_pw = (unsigned *)malloc(sizeof(unsigned) * (n + 1));
    g_pw[0] = 1 % n;
    for (unsigned i = 1; i <= n; i++) g_pw[i] = (unsigned)(((unsigned long long)g_pw[i - 1] * 10) % n);
    size_t sz = (size_t)(n + 1) * (n + 1) * n;
    g_feas = (unsigned char *)calloc(sz, 1);
    g_feas[fidx(0, 0, 0)] = 1;
    for (unsigned p = 1; p <= n; p++) {
        for (unsigned s = 0; s <= n; s++) {
            for (unsigned r = 0; r < n; r++) {
                unsigned char ok = 0;
                for (unsigned d = 0; d <= 9 && d <= s && !ok; d++) {
                    unsigned sub = (unsigned)(((unsigned long long)d * g_pw[p - 1]) % n);
                    unsigned r2 = (r + n - sub) % n;
                    if (g_feas[fidx(p - 1, s - d, r2)]) ok = 1;
                }
                g_feas[fidx(p, s, r)] = ok;
            }
        }
    }
    if (g_feas[fidx(n, n, 0)])
        A084032_dfs(n, n, 0, (seq_t)0, &total);
    free(g_feas);
    free(g_pw);
    return total;
}
