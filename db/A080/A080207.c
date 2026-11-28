/*
 * A080207  Let F(x) = 1 + x + 4x^2 + 9x^3 + ... = g.f. for A002835 (solid
 *          partitions restricted to two planes) and write F(x) =
 *          1/Product_{n>=1} (1-x^n)^a(n).
 * https://oeis.org/A080207
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, more
 * Formula:   Euler-transform inverse. With f(n) = A002835(n), b(n) =
 *            sum_{d|n} d*a(d) satisfies n*f(n) = sum_{k=1..n} b(k)*f(n-k), so
 *            a(n) = (b(n) - sum_{d|n,d<n} d*a(d))/n, and a(0) = 0. A002835
 *            itself is computed by a memoized search
 * Range:     i8 n <= 7, i16 n <= 23, i32 n <= 35, i64 n <= 35, i128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t A2835_key_hash(const uint16_t *key, size_t klen) {
    uint64_t h = 1469598103934665603ULL;
    size_t i;
    for (i = 0; i < klen; i++) {
        h ^= key[i];
        h *= 1099511628211ULL;
    }
    return h ^ (h >> 29);
}

typedef unsigned __int128 A2835_u128;

static uint16_t *A2835_pool = NULL;
static size_t A2835_pool_len = 0, A2835_pool_cap = 0;
static uint32_t *A2835_h_off = NULL;
static A2835_u128 *A2835_h_val = NULL;
static size_t A2835_h_cap = 0, A2835_h_cnt = 0;

static size_t A2835_find_slot(const uint16_t *key, size_t klen, uint64_t hv) {
    size_t mask = A2835_h_cap - 1, i = (size_t)(hv & mask);
    while (A2835_h_off[i]) {
        size_t o = A2835_h_off[i] - 1;
        if (2 + 2 * (size_t)A2835_pool[o + 1] == klen &&
            memcmp(A2835_pool + o, key, klen * sizeof(uint16_t)) == 0)
            return i;
        i = (i + 1) & mask;
    }
    return i;
}

static void A2835_table_init(void) {
    if (A2835_h_cap) return;
    A2835_h_cap = (size_t)1 << 16;
    A2835_h_off = (uint32_t *)calloc(A2835_h_cap, sizeof(uint32_t));
    A2835_h_val = (A2835_u128 *)malloc(A2835_h_cap * sizeof(A2835_u128));
}

static void A2835_table_grow(void) {
    size_t oc = A2835_h_cap, i;
    uint32_t *oo = A2835_h_off;
    A2835_u128 *ov = A2835_h_val;
    A2835_h_cap *= 2;
    A2835_h_off = (uint32_t *)calloc(A2835_h_cap, sizeof(uint32_t));
    A2835_h_val = (A2835_u128 *)malloc(A2835_h_cap * sizeof(A2835_u128));
    for (i = 0; i < oc; i++) {
        if (oo[i]) {
            size_t o = oo[i] - 1;
            size_t klen = 2 + 2 * (size_t)A2835_pool[o + 1];
            size_t s = A2835_find_slot(A2835_pool + o, klen, A2835_key_hash(A2835_pool + o, klen));
            A2835_h_off[s] = oo[i];
            A2835_h_val[s] = ov[i];
        }
    }
    free(oo);
    free(ov);
}

static A2835_u128 A2835_f_count(const uint16_t *key);

typedef struct {
    const uint16_t *rA, *rB;
    int L, m;
    uint16_t *sA, *sB, *kb, *tb;
    A2835_u128 sum;
} A2835_Gen;

static void A2835_gen(A2835_Gen *g, int j, int pa, int pb, int w) {
    if (j > 0) {
        int mm = g->m - w, t, nl = 0;
        g->kb[0] = (uint16_t)mm;
        for (t = 0; t < j; t++) {
            int amax = mm / (t + 1), bmax = mm / (2 * (t + 1));
            int A = g->sA[t] < amax ? g->sA[t] : amax;
            int B;
            if (A == 0) break;
            B = g->sB[t];
            if (B > bmax) B = bmax;
            if (B > A) B = A;
            g->kb[2 + t] = (uint16_t)A;
            g->tb[t] = (uint16_t)B;
            nl = t + 1;
        }
        g->kb[1] = (uint16_t)nl;
        for (t = 0; t < nl; t++) g->kb[2 + nl + t] = g->tb[t];
        g->sum += A2835_f_count(g->kb);
    }
    if (j < g->L) {
        int amax = g->rA[j], av, bv;
        if (amax > pa) amax = pa;
        if (amax > g->m - w) amax = g->m - w;
        for (av = 1; av <= amax; av++) {
            int bmax = g->rB[j];
            if (bmax > pb) bmax = pb;
            if (bmax > av) bmax = av;
            if (bmax > g->m - w - av) bmax = g->m - w - av;
            for (bv = 0; bv <= bmax; bv++) {
                g->sA[j] = (uint16_t)av;
                g->sB[j] = (uint16_t)bv;
                A2835_gen(g, j + 1, av, bv, w + av + bv);
            }
        }
    }
}

static A2835_u128 A2835_f_count(const uint16_t *key) {
    int m = key[0], L = key[1];
    size_t klen, slot;
    uint64_t hv;
    A2835_Gen g;
    if (m == 0) return 1;
    if (L == 0) return 0;
    klen = 2 + 2 * (size_t)L;
    hv = A2835_key_hash(key, klen);
    slot = A2835_find_slot(key, klen, hv);
    if (A2835_h_off[slot]) return A2835_h_val[slot];

    g.rA = key + 2;
    g.rB = key + 2 + L;
    g.L = L;
    g.m = m;
    g.sA = (uint16_t *)malloc((size_t)L * sizeof(uint16_t));
    g.sB = (uint16_t *)malloc((size_t)L * sizeof(uint16_t));
    g.tb = (uint16_t *)malloc((size_t)L * sizeof(uint16_t));
    g.kb = (uint16_t *)malloc((2 + 2 * (size_t)L) * sizeof(uint16_t));
    g.sum = 0;
    A2835_gen(&g, 0, 0xFFFF, 0xFFFF, 0);
    free(g.sA);
    free(g.sB);
    free(g.tb);
    free(g.kb);

    if ((A2835_h_cnt + 1) * 2 > A2835_h_cap) A2835_table_grow();
    if (A2835_pool_len + klen > A2835_pool_cap) {
        size_t nc = A2835_pool_cap ? A2835_pool_cap : 4096;
        while (nc < A2835_pool_len + klen) nc *= 2;
        A2835_pool = (uint16_t *)realloc(A2835_pool, nc * sizeof(uint16_t));
        A2835_pool_cap = nc;
    }
    slot = A2835_find_slot(key, klen, hv);
    memcpy(A2835_pool + A2835_pool_len, key, klen * sizeof(uint16_t));
    A2835_h_off[slot] = (uint32_t)(A2835_pool_len + 1);
    A2835_h_val[slot] = g.sum;
    A2835_pool_len += klen;
    A2835_h_cnt++;
    return g.sum;
}

static seq_t A2835_to_seq(A2835_u128 v) {
    seq_t r = 0;
    int i;
    for (i = 120; i >= 0; i -= 8) {
        r = (seq_t)(r << 8);
        r = (seq_t)(r + (int)((v >> i) & 0xFF));
    }
    return r;
}

static seq_t A002835_a(idx_t n) {
    int N = (int)n, L = 0, j;
    uint16_t *key;
    A2835_u128 v;
    if (n == 0) return 1;
    A2835_table_init();
    key = (uint16_t *)malloc((2 + 2 * (size_t)N) * sizeof(uint16_t));
    for (j = 0; j < N; j++) {
        int A = N / (j + 1);
        if (A == 0) break;
        L = j + 1;
    }
    key[0] = (uint16_t)N;
    key[1] = (uint16_t)L;
    for (j = 0; j < L; j++) {
        int A = N / (j + 1), B = N / (2 * (j + 1));
        if (B > A) B = A;
        key[2 + j] = (uint16_t)A;
        key[2 + L + j] = (uint16_t)B;
    }
    v = A2835_f_count(key);
    free(key);
    return A2835_to_seq(v);
}

seq_t a(idx_t n) {
    int N = (int)n, m, k, d;
    seq_t *f, *b, *av;
    seq_t res;
    if (n == 0) return 0;
    f = mem_new(seq_t, N + 1);
    b = mem_new(seq_t, N + 1);
    av = mem_new(seq_t, N + 1);
    for (m = 0; m <= N; m++) f[m] = A002835_a((idx_t)m);
    for (m = 1; m <= N; m++) {
        seq_t s = (seq_t)m * f[m];
        seq_t t;
        for (k = 1; k < m; k++) s -= b[k] * f[m - k];
        b[m] = s;
        t = s;
        for (d = 1; d < m; d++)
            if (m % d == 0) t -= (seq_t)d * av[d];
        av[m] = t / m;
    }
    res = av[N];
    mem_free(f);
    mem_free(b);
    mem_free(av);
    return res;
}
