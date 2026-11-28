/*
 * A340655  Number of twice-balanced factorizations of n.
 * https://oeis.org/A340655
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of multiset factorizations of n into factors > 1
 *            with exactly w factors and max Omega(factor) = w, where w =
 *            omega(n); a(1)=1 (empty). Computed by recursive search over
 *            divisors
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t *g_div;
static int *g_om;
static int g_k;

static seq_t tw_rec(idx_t m, long start, int cnt, int mx) {
    if (m == 1) return (cnt == g_k && mx == g_k) ? 1 : 0;
    if (cnt >= g_k) return 0;
    seq_t total = 0;
    for (long i = start; i >= 1; i--) {
        idx_t d = g_div[i];
        if (d > m) continue;
        if (m % d != 0) continue;
        int o = g_om[i];
        total += tw_rec(m / d, i, cnt + 1, o > mx ? o : mx);
    }
    return total;
}

static int tw_bigomega(idx_t x) {
    int c = 0;
    for (idx_t p = 2; p <= x / p; p++)
        while (x % p == 0) { x /= p; c++; }
    if (x > 1) c++;
    return c;
}

static int tw_omega(idx_t x) {
    int c = 0;
    for (idx_t p = 2; p <= x / p; p++)
        if (x % p == 0) {
            c++;
            while (x % p == 0) x /= p;
        }
    if (x > 1) c++;
    return c;
}

seq_t a(idx_t n) {
    if (n <= 1) return 1;
    int k = tw_omega(n);
    size_t cap = 16, cnt = 0;
    idx_t *small = (idx_t *)malloc(cap * sizeof(idx_t));
    idx_t *large = (idx_t *)malloc(cap * sizeof(idx_t));
    size_t lc = 0;
    for (idx_t d = 1; d <= n / d; d++) {
        if (n % d == 0) {
            if (cnt == cap || lc == cap) {
                cap *= 2;
                small = (idx_t *)realloc(small, cap * sizeof(idx_t));
                large = (idx_t *)realloc(large, cap * sizeof(idx_t));
            }
            small[cnt++] = d;
            if (d != n / d) large[lc++] = n / d;
        }
    }
    size_t total = cnt + lc;
    idx_t *divs = (idx_t *)malloc(total * sizeof(idx_t));
    for (size_t i = 0; i < cnt; i++) divs[i] = small[i];
    for (size_t i = 0; i < lc; i++) divs[cnt + i] = large[lc - 1 - i];
    free(small);
    free(large);
    int *om = (int *)malloc(total * sizeof(int));
    for (size_t i = 0; i < total; i++) om[i] = tw_bigomega(divs[i]);
    g_div = divs;
    g_om = om;
    g_k = k;
    seq_t r = tw_rec(n, (long)total - 1, 0, 0);
    free(divs);
    free(om);
    return r;
}
