/*
 * A331747  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A009194(i) = A009194(j) and A278222(i) = A278222(j) for all i,
 *          j.
 * https://oeis.org/A331747
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A009194(n), A278222(n)], where A009194(n) = gcd(n, sigma(n));
 *            computed incrementally with memoized representatives
 * Range:     u8 n <= 137, u16 n <= 17639, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A009194_sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

static seq_t A009194_a(idx_t n)
{
    if (n == 0)
        return 0;
    seq_t s = A009194_sigma_of(n);
    return gcd((seq_t)n, s);
}

static const unsigned A278222_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A278222_a(idx_t n)
{
    int e[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    idx_t m = n;
    int idx = 0;
    while (m > 0) {
        if (m & 1) {
            e[idx]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            idx++;
        }
    }
    int v[72];
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    seq_t result = 1;
    for (i = 0; i < cnt && i < 64; i++) {
        for (k = 0; k < v[i]; k++) result *= (seq_t)A278222_pr[i];
    }
    return result;
}

static seq_t *g_r1 = 0;
static seq_t *g_r2 = 0;
static size_t g_nreps = 0;
static size_t g_repcap = 0;
static idx_t *g_lab = 0;
static idx_t g_done = 0;
static idx_t g_labcap = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > g_labcap) {
        idx_t nc = g_labcap ? g_labcap : 1024;
        while (nc < n) nc *= 2;
        g_lab = (idx_t *)realloc(g_lab, (size_t)(nc + 1) * sizeof(idx_t));
        g_labcap = nc;
    }
    while (g_done < n) {
        idx_t k = g_done + 1;
        seq_t p1 = A009194_a(k);
        seq_t p2 = A278222_a(k);
        size_t f = g_nreps;
        for (size_t i = 0; i < g_nreps; i++) {
            if (g_r1[i] == p1 && g_r2[i] == p2) { f = i; break; }
        }
        if (f == g_nreps) {
            if (g_nreps == g_repcap) {
                size_t nc = g_repcap ? g_repcap * 2 : 256;
                if (g_repcap == 0) {
                    g_r1 = mem_new(seq_t, nc);
                    g_r2 = mem_new(seq_t, nc);
                } else {
                    g_r1 = mem_resize(seq_t, g_r1, nc);
                    g_r2 = mem_resize(seq_t, g_r2, nc);
                }
                g_repcap = nc;
            }
            g_r1[g_nreps] = p1;
            g_r2[g_nreps] = p2;
            g_nreps++;
        }
        g_lab[k] = (idx_t)(f + 1);
        g_done = k;
    }
    return (seq_t)g_lab[n];
}
