/*
 * A059360  a(n) = A059333(2^n).
 * https://oeis.org/A059360
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = A059333(2^n) = least m>=1 with Omega(2^n)+Omega(m) =
 *            Omega(2^n+m), i.e. Omega(m+2^n) = n+Omega(m). Computed by
 *            search: enumerate all s<=L with Omega(s)>=n via DFS over primes
 *            (L doubled until a hit), test m=s-2^n
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *g_pr = NULL;
static size_t g_np = 0;
static uint64_t g_L, g_pn, g_best;
static unsigned g_n;

static void build_pr(uint64_t lim)
{
    char *c = (char *)calloc((size_t)lim + 1, 1);
    size_t cnt = 0;
    uint64_t i, j;
    free(g_pr);
    g_pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)lim + 1));
    for (i = 2; i <= lim; i++) {
        if (!c[i]) {
            g_pr[cnt++] = (uint32_t)i;
            for (j = i * i; j <= lim; j += i) c[j] = 1;
        }
    }
    g_np = cnt;
    free(c);
}

static int omega_eq(uint64_t x, unsigned target)
{
    unsigned cnt = 0;
    size_t i;
    for (i = 0; i < g_np; i++) {
        uint64_t p = g_pr[i];
        if (p * p > x) break;
        while (x % p == 0) {
            x /= p;
            if (++cnt > target) return 0;
        }
    }
    if (x > 1) cnt++;
    return cnt == target;
}

static void dfs(uint64_t s, size_t idx, unsigned om)
{
    size_t i;
    if (om >= g_n && s > g_pn) {
        uint64_t m = s - g_pn;
        if (m < g_best && omega_eq(m, om - g_n)) g_best = m;
    }
    for (i = idx; i < g_np; i++) {
        uint64_t p = g_pr[i];
        unsigned need = om < g_n ? g_n - om : 1, k;
        uint64_t t = s;
        int ok = 1;
        for (k = 0; k < need; k++) {
            if (t > g_L / p) { ok = 0; break; }
            t *= p;
        }
        if (!ok) break;
        dfs(s * p, i, om + 1);
    }
}

seq_t a(idx_t n)
{
    uint64_t L, P, S, r;
    g_n = (unsigned)n;
    g_pn = (uint64_t)1 << n;
    for (L = g_pn << 2;; L <<= 1) {
        P = L >> (n > 0 ? n - 1 : 0);
        r = 1;
        while (r * r <= L) r++;
        S = P > r + 2 ? P : r + 2;
        if (S < 3) S = 3;
        build_pr(S);
        g_L = L;
        g_best = UINT64_MAX;
        dfs(1, 0, 0);
        if (g_best != UINT64_MAX) return (seq_t)g_best;
    }
}
