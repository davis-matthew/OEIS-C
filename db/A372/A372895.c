/*
 * A372895  Squarefree terms of A129802 whose prime factors are neither elite
 *          (A102742) nor anti-elite (A128852), where A129802 is the possible
 *          bases for Pepin's primality test for Fermat numbers.
 * https://oeis.org/A372895
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over odd k: k is a term iff k is squarefree, every prime
 *            p | k has Legendre(F_m, p) taking both signs over the eventual
 *            cycle of 2^(2^m) mod p, and Jacobi(F_m, k) = -1 over the whole
 *            eventual cycle of 2^(2^m) mod k (all large m)
 * Range:     u8 none, u16 n <= 13, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   jacobi, mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/jacobi.h"
#include "../utils/mulmod.h"

#define A372895_CACHE 4194304u

static unsigned char *a372895_pc = 0;
static uint64_t *a372895_terms = 0;
static size_t a372895_cnt = 0, a372895_cap = 0;
static uint64_t a372895_next = 3;

static uint64_t a372895_sq(uint64_t x, uint64_t m) {
    if (m < 4294967296ULL) return (x * x) % m;
    return mulmod(x, x, m);
}

/* 2^(2^64) mod m: past the pre-period for every odd m */
static uint64_t a372895_start(uint64_t m) {
    uint64_t x = 2 % m;
    int i;
    for (i = 0; i < 64; i++) x = a372895_sq(x, m);
    return x;
}

static bool a372895_neither_raw(uint64_t p) {
    uint64_t x = a372895_start(p);
    bool pos = false, neg = false;
    uint64_t y = x;
    do {
        int s = jacobi((y + 1) % p, p);
        if (s == 1) pos = true;
        else if (s == -1) neg = true;
        if (pos && neg) return true;
        y = a372895_sq(y, p);
    } while (y != x);
    return false;
}

static bool a372895_neither(uint64_t p) {
    if (p < A372895_CACHE) {
        if (!a372895_pc) a372895_pc = (unsigned char *)calloc(A372895_CACHE, 1);
        if (!a372895_pc[p]) a372895_pc[p] = a372895_neither_raw(p) ? 2 : 1;
        return a372895_pc[p] == 2;
    }
    return a372895_neither_raw(p);
}

static bool a372895_test(uint64_t k) {
    uint64_t x0 = a372895_start(k);
    uint64_t x = x0;
    int i;
    /* quick filter over the first stretch of the cycle */
    for (i = 0; i < 40; i++) {
        if (jacobi((x + 1) % k, k) != -1) return false;
        x = a372895_sq(x, k);
        if (x == x0) break;
    }
    /* squarefree, all prime factors neither elite nor anti-elite */
    uint64_t r = k, d;
    for (d = 3; d * d <= r; d += 2) {
        if (r % d == 0) {
            r /= d;
            if (r % d == 0) return false;
            if (!a372895_neither(d)) return false;
        }
    }
    if (r > 1 && !a372895_neither(r)) return false;
    /* full check over the eventual cycle mod k */
    x = x0;
    do {
        if (jacobi((x + 1) % k, k) != -1) return false;
        x = a372895_sq(x, k);
    } while (x != x0);
    return true;
}

seq_t a(idx_t n) {
    while (a372895_cnt < (size_t)n) {
        uint64_t k = a372895_next;
        a372895_next += 2;
        if (a372895_test(k)) {
            if (a372895_cnt == a372895_cap) {
                a372895_cap = a372895_cap ? a372895_cap * 2 : 64;
                a372895_terms = (uint64_t *)realloc(a372895_terms, a372895_cap * sizeof(uint64_t));
            }
            a372895_terms[a372895_cnt++] = k;
        }
    }
    return (seq_t)a372895_terms[n - 1];
}
