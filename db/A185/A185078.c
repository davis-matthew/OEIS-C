/*
 * A185078  Numbers k for which A064380(k) = k/2.
 * https://oeis.org/A185078
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A064380(k) = k/2; found by an incremental
 *            search over even k. A064380(k) is counted exactly: enumerate the
 *            allowed prime-power parts of j<k (exponent f of p with f &
 *            v_p(k) == 0), then count the cofactors coprime to rad(k) by
 *            inclusion-exclusion
 * Range:     u8 n <= 8, u16 n <= 13, u32 n <= 201, u64 n <= 201,
 *            u128 n <= 201, big any n
 * Validated: full, pass, 201 terms through n = 201 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

static uint32_t *spf_tab = NULL;
static uint64_t spf_lim = 0;

static void spf_build(uint64_t lim)
{
    if (spf_tab) free(spf_tab);
    spf_tab = (uint32_t *)malloc((size_t)(lim + 1) * sizeof(uint32_t));
    spf_lim = lim;
    for (uint64_t i = 0; i <= lim; i++) spf_tab[i] = 0;
    for (uint64_t i = 2; i <= lim; i++) {
        if (spf_tab[i] == 0) {
            for (uint64_t j = i; j <= lim; j += i)
                if (spf_tab[j] == 0) spf_tab[j] = (uint32_t)i;
        }
    }
}

static uint64_t g_pr[16];
static uint64_t g_ex[16];
static int g_w;
static uint64_t g_N;
static uint64_t g_sub[1 << 12];
static int g_sgn[1 << 12];
static long long g_cnt;

static void dfs_count(int i, uint64_t P)
{
    if (i == g_w) {
        uint64_t M = g_N / P;
        int total = 1 << g_w;
        long long s = 0;
        for (int m = 0; m < total; m++) {
            uint64_t d = g_sub[m];
            if (d > M) continue;
            s += g_sgn[m] * (long long)(M / d);
        }
        g_cnt += s;
        return;
    }
    uint64_t p = g_pr[i];
    uint64_t e = g_ex[i];
    uint64_t f = 0, pw = 1;
    while (P * pw <= g_N) {
        if ((f & e) == 0) dfs_count(i + 1, P * pw);
        pw *= p;
        f++;
    }
}

static uint64_t iphi_count(uint64_t k)
{
    int w = 0;
    uint64_t t = k;
    while (t > 1) {
        uint64_t p = spf_tab[t];
        uint64_t e = 0;
        while (t % p == 0) { t /= p; e++; }
        g_pr[w] = p;
        g_ex[w] = e;
        w++;
    }
    g_w = w;
    g_N = k - 1;
    g_sub[0] = 1;
    g_sgn[0] = 1;
    for (int i = 0; i < w; i++) {
        int base = 1 << i;
        for (int m = 0; m < base; m++) {
            g_sub[base + m] = g_sub[m] * g_pr[i];
            g_sgn[base + m] = -g_sgn[m];
        }
    }
    g_cnt = 0;
    dfs_count(0, 1);
    return (uint64_t)g_cnt;
}

static uint64_t *found = NULL;
static size_t found_n = 0, found_cap = 0;
static uint64_t next_k = 2;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (found_n < (size_t)n) {
        uint64_t k = next_k;
        if (k > spf_lim) {
            uint64_t nl = spf_lim ? spf_lim * 2 : (1u << 20);
            if (nl < k) nl = k;
            spf_build(nl);
        }
        if (iphi_count(k) * 2 == k) {
            if (found_n == found_cap) {
                found_cap = found_cap ? found_cap * 2 : 256;
                found = (uint64_t *)realloc(found, found_cap * sizeof(uint64_t));
            }
            found[found_n++] = k;
        }
        next_k += 2;
    }
    return (seq_t)found[n - 1];
}
