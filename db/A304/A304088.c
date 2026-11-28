/*
 * A304088  Restricted growth sequence transform of A278222(A304083(n)).
 * https://oeis.org/A304088
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of b(n) = A278222(A304083(n)), labels
 *            1,2,3,... in order of first appearance; computed by direct
 *            simulation
 * Range:     u8 n <= 134, u16 n <= 29454, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static const unsigned A304088_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A304088_A278222(uint64_t n)
{
    int e[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    uint64_t m = n;
    int idx = 0;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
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
    for (i = 0; i < cnt && i < 64; i++)
        for (k = 0; k < v[i]; k++) result *= (seq_t)A304088_pr[i];
    return result;
}

static uint64_t *tm_terms = 0;
static uint64_t tm_len = 0, tm_cap = 0;
static unsigned char *tm_used = 0;
static uint64_t tm_usedcap = 0;

static void tm_ensure_used(uint64_t v)
{
    if (v < tm_usedcap) return;
    uint64_t nc = tm_usedcap ? tm_usedcap : 1024;
    while (nc <= v) nc <<= 1;
    unsigned char *p = (unsigned char *)realloc(tm_used, (size_t)nc);
    memset(p + tm_usedcap, 0, (size_t)(nc - tm_usedcap));
    tm_used = p;
    tm_usedcap = nc;
}

static unsigned tm_bl(uint64_t x)
{
    unsigned L = 0;
    while (x) { L++; x >>= 1; }
    return L;
}

static uint64_t tm_f(uint64_t k)
{
    unsigned L = tm_bl(k);
    return (((uint64_t)3) << (L - 1)) - 1 - k;
}

static uint64_t tm_next(uint64_t a)
{
    uint64_t best = 0;
    int found = 0;
    uint64_t bf = 0;
    uint64_t s = a;
    while (s) {
        if (!tm_used[s]) {
            uint64_t f = tm_f(s);
            if (!found || f < bf) { found = 1; bf = f; best = s; }
        }
        s = (s - 1) & a;
    }
    if (found) return best;
    unsigned L0 = tm_bl(a);
    if (L0 == 0) L0 = 1;
    for (unsigned L = L0; L < 63; L++) {
        uint64_t full = (((uint64_t)1) << L) - 1;
        uint64_t m = full & ~a;
        if (L > tm_bl(a)) m &= ~(((uint64_t)1) << (L - 1));
        tm_ensure_used(full);
        uint64_t t = 0;
        for (;;) {
            uint64_t k = full ^ t;
            if (k != 0 && !tm_used[k]) return k;
            if (t == m) break;
            t = (t - m) & m;
        }
    }
    return 0;
}

static uint64_t A304088_A304083(uint64_t n)
{
    if (tm_len == 0) {
        tm_cap = 1024;
        tm_terms = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)tm_cap);
        tm_ensure_used(1023);
        tm_terms[0] = 0;
        tm_used[0] = 1;
        tm_len = 1;
    }
    while (tm_len <= n) {
        uint64_t v = tm_next(tm_terms[tm_len - 1]);
        tm_ensure_used(v);
        tm_used[v] = 1;
        if (tm_len >= tm_cap) {
            tm_cap *= 2;
            tm_terms = (uint64_t *)realloc(tm_terms, sizeof(uint64_t) * (size_t)tm_cap);
        }
        tm_terms[tm_len++] = v;
    }
    return tm_terms[n];
}

static uint32_t *rg_lab = 0;
static uint64_t rg_len = 0, rg_cap = 0;
static seq_t *rg_dist = 0;
static uint64_t rg_nd = 0, rg_dcap = 0;

seq_t a(idx_t n)
{
    if (rg_cap == 0) {
        rg_cap = 1024;
        rg_lab = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)rg_cap);
        rg_dcap = 256;
        rg_dist = mem_new(seq_t, rg_dcap);
    }
    while (rg_len <= (uint64_t)n) {
        seq_t b = A304088_A278222(A304088_A304083(rg_len));
        uint64_t i;
        for (i = 0; i < rg_nd; i++) if (rg_dist[i] == b) break;
        if (i == rg_nd) {
            if (rg_nd >= rg_dcap) {
                rg_dcap *= 2;
                rg_dist = mem_resize(seq_t, rg_dist, rg_dcap);
            }
            rg_dist[rg_nd++] = b;
        }
        if (rg_len >= rg_cap) {
            rg_cap *= 2;
            rg_lab = (uint32_t *)realloc(rg_lab, sizeof(uint32_t) * (size_t)rg_cap);
        }
        rg_lab[rg_len++] = (uint32_t)(i + 1);
    }
    return (seq_t)rg_lab[n];
}
