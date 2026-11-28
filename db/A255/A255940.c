/*
 * A255940  Inverse permutation to A249167.
 * https://oeis.org/A255940
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A249167(k) = n (inverse permutation);
 *            computed by greedy generation of A249167 until n appears
 * Range:     u8 n <= 136, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *P_terms = NULL;
static size_t P_cnt = 0, P_cap = 0;
static uint64_t *P_pos = NULL;
static size_t P_ucap = 0;
static uint64_t P_low = 1;

static void P_grow(size_t need) {
    if (need < P_ucap) return;
    size_t nc = P_ucap ? P_ucap : 1024;
    while (nc <= need) nc *= 2;
    uint64_t *p = (uint64_t *)realloc(P_pos, nc * sizeof(uint64_t));
    if (!p) abort();
    memset(p + P_ucap, 0, (nc - P_ucap) * sizeof(uint64_t));
    P_pos = p;
    P_ucap = nc;
}

static void P_push(uint64_t v) {
    if (P_cnt == P_cap) {
        size_t nc = P_cap ? P_cap * 2 : 1024;
        uint64_t *p = (uint64_t *)realloc(P_terms, nc * sizeof(uint64_t));
        if (!p) abort();
        P_terms = p;
        P_cap = nc;
    }
    P_terms[P_cnt++] = v;
    P_grow((size_t)v);
    P_pos[v] = (uint64_t)P_cnt;
}

typedef struct { uint64_t p; uint64_t e; } P_pe;

static int P_factor(uint64_t x, P_pe *out) {
    int c = 0;
    for (uint64_t p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            uint64_t e = 0;
            while (x % p == 0) { x /= p; e++; }
            out[c].p = p; out[c].e = e; c++;
        }
    }
    if (x > 1) { out[c].p = x; out[c].e = 1; c++; }
    return c;
}

static bool P_share(uint64_t m, const P_pe *f, int c) {
    for (int i = 0; i < c; i++) {
        uint64_t p = f[i].p;
        if (m % p) continue;
        uint64_t v = 0;
        while (m % p == 0) { m /= p; v++; }
        if (v & f[i].e) return true;
    }
    return false;
}

static void P_extend(void) {
    P_pe fa[70], fb[70];
    uint64_t x = P_terms[P_cnt - 2];
    uint64_t y = P_terms[P_cnt - 1];
    int ca = P_factor(x, fa);
    int cb = P_factor(y, fb);
    while (1) {
        P_grow((size_t)P_low);
        if (!P_pos[P_low]) break;
        P_low++;
    }
    for (uint64_t m = P_low;; m++) {
        P_grow((size_t)m);
        if (P_pos[m]) continue;
        if (P_share(m, fa, ca) && !P_share(m, fb, cb)) {
            P_push(m);
            return;
        }
    }
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (P_cnt == 0) {
        P_push(1);
        P_push(2);
        P_push(3);
    }
    P_grow((size_t)n);
    while (P_pos[(size_t)n] == 0) {
        P_extend();
        P_grow((size_t)n);
    }
    return (seq_t)P_pos[(size_t)n];
}
