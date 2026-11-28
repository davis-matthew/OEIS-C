/*
 * A349223  Numbers k with a record number of ways to factor k into composite
 *          factors.
 * https://oeis.org/A349223
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (in increasing order) where A050370(k) sets a new
 *            record, with value 0 for k = 1. Search: only numbers whose prime
 *            exponents do not increase are checked (count depends only on the
 *            exponent signature). Counts come from the derivation identity on
 *            the Dirichlet series G(s) = Prod_{m co...
 * Range:     u8 n <= 8, u16 n <= 40, u32 n <= 128, u64 n <= 200,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 a349223_u128;

#define A349223_NP 40
#define A349223_ME 128

static const unsigned a349223_pr[A349223_NP] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173};

static a349223_u128 a349223_pw[A349223_NP][A349223_ME];
static bool a349223_pw_init = false;

/* hash table: canonical value -> G */
static a349223_u128 *a349223_hk = NULL, *a349223_hv = NULL;
static size_t a349223_hcap = 0, a349223_hcnt = 0;

/* records */
static a349223_u128 *a349223_recs = NULL;
static size_t a349223_cnt = 0, a349223_rcap = 0;
static a349223_u128 a349223_done = 0, a349223_best = 0;
static bool a349223_started = false, a349223_atmax = false;

/* candidate list for a stage */
static a349223_u128 *a349223_cand = NULL;
static size_t a349223_nc = 0, a349223_ncap = 0;
static a349223_u128 a349223_lo, a349223_hi;

static size_t a349223_hash(a349223_u128 k)
{
    uint64_t h = (uint64_t)k ^ ((uint64_t)(k >> 64) * 0xC2B2AE3D27D4EB4FULL);
    h *= 0x9E3779B97F4A7C15ULL;
    h ^= h >> 29;
    return (size_t)h;
}

static void a349223_hput(a349223_u128 k, a349223_u128 v);

static void a349223_hgrow(void)
{
    size_t oc = a349223_hcap;
    a349223_u128 *ok = a349223_hk, *ov = a349223_hv;
    size_t nc = oc ? oc * 2 : 4096;
    a349223_hk = (a349223_u128 *)calloc(nc, sizeof(a349223_u128));
    a349223_hv = (a349223_u128 *)calloc(nc, sizeof(a349223_u128));
    a349223_hcap = nc;
    a349223_hcnt = 0;
    for (size_t i = 0; i < oc; i++)
        if (ok[i]) a349223_hput(ok[i], ov[i]);
    free(ok);
    free(ov);
}

static void a349223_hput(a349223_u128 k, a349223_u128 v)
{
    if (2 * (a349223_hcnt + 1) > a349223_hcap) a349223_hgrow();
    size_t m = a349223_hcap - 1, i = a349223_hash(k) & m;
    while (a349223_hk[i] && a349223_hk[i] != k) i = (i + 1) & m;
    if (!a349223_hk[i]) a349223_hcnt++;
    a349223_hk[i] = k;
    a349223_hv[i] = v;
}

static a349223_u128 a349223_hget(a349223_u128 k)
{
    if (!a349223_hcap) return 0;
    size_t m = a349223_hcap - 1, i = a349223_hash(k) & m;
    while (a349223_hk[i]) {
        if (a349223_hk[i] == k) return a349223_hv[i];
        i = (i + 1) & m;
    }
    return 0;
}

static void a349223_init_pw(void)
{
    a349223_u128 MX = ~(a349223_u128)0;
    for (int i = 0; i < A349223_NP; i++) {
        a349223_u128 p = a349223_pr[i], c = 1;
        for (int e = 0; e < A349223_ME; e++) {
            a349223_pw[i][e] = c;
            if (c == MX || c > MX / p) c = MX; else c *= p;
        }
    }
    a349223_pw_init = true;
}

/* G(x) for x with nonincreasing exponents; all canonical proper divisors already in table */
static a349223_u128 a349223_G(a349223_u128 x)
{
    int e[A349223_NP], f[A349223_NP], fs[A349223_NP];
    int k = 0, Om = 0;
    a349223_u128 y = x;
    while (y > 1 && k < A349223_NP) {
        unsigned p = a349223_pr[k];
        int c = 0;
        while (y % p == 0) { y /= p; c++; }
        e[k++] = c;
        Om += c;
    }
    if (Om == 0) return 1;
    for (int i = 0; i < k; i++) f[i] = 0;
    int sf = 0;
    a349223_u128 sum = 0;
    for (;;) {
        int S = Om - sf;
        if (S >= 2) {
            int g = 0;
            for (int i = 0; i < k; i++) {
                int d = e[i] - f[i];
                if (d) {
                    int aa = g, bb = d;
                    while (bb) { int t = aa % bb; aa = bb; bb = t; }
                    g = aa;
                }
            }
            long H = 0;
            for (int t = 1; t <= g; t++)
                if (g % t == 0 && S / t >= 2) H += S / t;
            if (H) {
                int m = 0;
                for (int i = 0; i < k; i++) {
                    int v = f[i];
                    if (!v) continue;
                    int j = m++;
                    while (j > 0 && fs[j - 1] < v) { fs[j] = fs[j - 1]; j--; }
                    fs[j] = v;
                }
                a349223_u128 c = 1;
                for (int j = 0; j < m; j++) c *= a349223_pw[j][fs[j]];
                a349223_u128 gv = a349223_hget(c);
                if (gv) sum += (a349223_u128)H * gv;
            }
        }
        /* next f */
        int i = 0;
        for (; i < k; i++) {
            if (f[i] < e[i]) { f[i]++; sf++; break; }
            sf -= f[i];
            f[i] = 0;
        }
        if (i == k) break;
        if (sf == Om) break;   /* f == e is the last vector; d = 1 excluded */
    }
    return sum / (a349223_u128)Om;
}

static void a349223_dfs(int pi, int maxe, a349223_u128 cur)
{
    if (!a349223_started || cur > a349223_lo) {
        if (a349223_nc == a349223_ncap) {
            size_t nc = a349223_ncap ? a349223_ncap * 2 : 1024;
            a349223_cand = (a349223_u128 *)realloc(a349223_cand, nc * sizeof(a349223_u128));
            a349223_ncap = nc;
        }
        a349223_cand[a349223_nc++] = cur;
    }
    if (pi >= A349223_NP) return;
    a349223_u128 p = a349223_pr[pi];
    for (int e = 1; e <= maxe; e++) {
        if (cur > a349223_hi / p) break;
        cur *= p;
        a349223_dfs(pi + 1, e, cur);
    }
}

static int a349223_cmp(const void *x, const void *y)
{
    a349223_u128 u = *(const a349223_u128 *)x, v = *(const a349223_u128 *)y;
    return (u > v) - (u < v);
}

static void a349223_push(a349223_u128 x)
{
    if (a349223_cnt == a349223_rcap) {
        size_t nc = a349223_rcap ? a349223_rcap * 2 : 256;
        a349223_recs = (a349223_u128 *)realloc(a349223_recs, nc * sizeof(a349223_u128));
        a349223_rcap = nc;
    }
    a349223_recs[a349223_cnt++] = x;
}

static void a349223_build(a349223_u128 L)
{
    if (!a349223_pw_init) a349223_init_pw();
    a349223_lo = a349223_done;
    a349223_hi = L;
    a349223_nc = 0;
    a349223_dfs(0, A349223_ME - 1, (a349223_u128)1);
    qsort(a349223_cand, a349223_nc, sizeof(a349223_u128), a349223_cmp);
    for (size_t i = 0; i < a349223_nc; i++) {
        a349223_u128 x = a349223_cand[i];
        a349223_u128 g = a349223_G(x);
        a349223_hput(x, g);
        a349223_u128 val = (x == 1) ? 0 : g;
        if (a349223_cnt == 0) {
            a349223_best = val;
            a349223_push(x);
        } else if (val > a349223_best) {
            a349223_best = val;
            a349223_push(x);
        }
    }
    a349223_started = true;
    a349223_done = L;
}

static seq_t a349223_to_seq(a349223_u128 v)
{
    uint64_t hi = (uint64_t)(v >> 64), lo = (uint64_t)v;
    seq_t r;
    if (hi) {
        r = (seq_t)hi;
        r <<= 32;
        r <<= 32;
        r += (seq_t)lo;
    } else {
        r = (seq_t)lo;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (n > (idx_t)a349223_cnt) {
        if (a349223_atmax) return (seq_t)0;
        a349223_u128 L;
        a349223_u128 MX = ~(a349223_u128)0;
        if (!a349223_started) L = 16;
        else if (a349223_done > MX / 4) { L = MX >> 8; a349223_atmax = true; }
        else L = a349223_done * 4;
        if (L <= a349223_done) { a349223_atmax = true; return (seq_t)0; }
        a349223_build(L);
    }
    return a349223_to_seq(a349223_recs[n - 1]);
}
