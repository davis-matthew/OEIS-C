/*
 * A167856  Indices of records in A167401.
 * https://oeis.org/A167856
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index m where A167401(m) exceeds all earlier terms;
 *            A167401(m) = min k with d(m*k) = 2*d(k). Computed by scanning m
 *            = 2, 3, ... with a bounded DFS over exponents of the primes of m
 * Range:     u8 n <= 17, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef unsigned __int128 rec_u128;

static int       g_m;
static uint64_t  g_p[20];
static uint64_t  g_e[20];
static rec_u128  g_B;
static rec_u128  g_best;
static bool      g_found;
static bool      g_stop;

static uint64_t rec_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void rec_dfs(int i, uint64_t num, uint64_t den, rec_u128 k)
{
    if (g_found && g_stop) return;
    if (i < 0) {
        if (num == 2 * den) {
            g_found = true;
            g_best = k;
            g_B = k - 1;
        }
        return;
    }
    uint64_t tn = 2 * den, td = num;
    uint64_t g = rec_gcd(tn, td);
    tn /= g; td /= g;
    if (tn <= td) return;
    uint64_t diff = tn - td;
    uint64_t e = g_e[i], p = g_p[i];
    uint64_t need = e * td;
    if (i == 0) {
        if (need % diff) return;
        uint64_t f1 = need / diff;
        if (f1 < 1 || f1 > 128) return;
        uint64_t f = f1 - 1;
        rec_u128 lim = g_B / k;
        rec_u128 pw = 1;
        for (uint64_t j = 0; j < f; ++j) {
            if (pw > lim / p) return;
            pw *= p;
        }
        if (pw > lim) return;
        g_found = true;
        g_best = k * pw;
        g_B = g_best - 1;
        return;
    }
    uint64_t f1 = (need + diff - 1) / diff;
    if (f1 < 1) f1 = 1;
    if (f1 > 128) return;
    uint64_t f = f1 - 1;
    rec_u128 pw = 1;
    {
        rec_u128 lim = g_B / k;
        for (uint64_t j = 0; j < f; ++j) {
            if (pw > lim / p) return;
            pw *= p;
        }
    }
    for (;;) {
        rec_u128 lim = g_B / k;
        if (pw > lim) break;
        uint64_t nn = num * (e + f + 1);
        uint64_t nd = den * (f + 1);
        uint64_t gg = rec_gcd(nn, nd);
        nn /= gg; nd /= gg;
        rec_dfs(i - 1, nn, nd, k * pw);
        if (g_found && g_stop) return;
        lim = g_B / k;
        if (pw > lim / p) break;
        pw *= p;
        ++f;
        if (f > 128) break;
    }
}

static bool rec_setup(uint64_t n)
{
    g_m = 0;
    uint64_t t = n;
    if (t % 2 == 0) {
        uint64_t e = 0;
        while (t % 2 == 0) { t /= 2; ++e; }
        g_p[g_m] = 2; g_e[g_m] = e; ++g_m;
    }
    for (uint64_t q = 3; q * q <= t; q += 2) {
        if (t % q == 0) {
            uint64_t e = 0;
            while (t % q == 0) { t /= q; ++e; }
            g_p[g_m] = q; g_e[g_m] = e; ++g_m;
        }
    }
    if (t > 1) { g_p[g_m] = t; g_e[g_m] = 1; ++g_m; }
    return true;
}

/* does a solution k <= B exist? */
static bool rec_exists(rec_u128 B)
{
    g_B = B; g_found = false; g_stop = true;
    if (B == 0) return false;
    rec_dfs(g_m - 1, 1, 1, 1);
    return g_found;
}

/* exact minimum, searching with doubling bounds; saturates */
static rec_u128 rec_exact(rec_u128 M)
{
    rec_u128 B = M * 2;
    if (B < 1) B = 1;
    const rec_u128 cap = ((rec_u128)1) << 125;
    for (;;) {
        g_B = B; g_found = false; g_stop = false;
        rec_dfs(g_m - 1, 1, 1, 1);
        if (g_found) return g_best;
        if (B >= cap) return cap;
        B *= 2;
    }
}

#define REC_MAX_TERMS 512
static uint64_t rec_terms[REC_MAX_TERMS];
static size_t   rec_count = 0;
static uint64_t rec_next = 2;
static rec_u128 rec_M = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (rec_count < (size_t)n && rec_count < REC_MAX_TERMS) {
        uint64_t m = rec_next++;
        rec_setup(m);
        if (!rec_exists(rec_M)) {
            rec_M = rec_exact(rec_M);
            rec_terms[rec_count++] = m;
        }
    }
    if (n > REC_MAX_TERMS) return (seq_t)0;
    return (seq_t)rec_terms[n - 1];
}
