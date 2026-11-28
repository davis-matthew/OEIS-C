/*
 * A113738  Continued fraction expansion of the constant given by Sum_{n>=0}
 *          A083952(n)/2^(n+1).
 * https://oeis.org/A113738
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th partial quotient of the continued fraction of C =
 *            Sum_{k>=0} A083952(k)/2^(k+1). C is bracketed by the exact
 *            rationals L = Sum_{k<=M} A083952(k)/2^(k+1) and L + 2/2^(M+1);
 *            the continued fraction is run on both bounds and the quotients
 *            are kept while they agree
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 101 terms through n = 100 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A113738_bitlen(const uint32_t *x, size_t W) {
    size_t i = W;
    while (i > 0 && x[i - 1] == 0) i--;
    if (i == 0) return 0;
    uint32_t v = x[i - 1];
    int b = 0;
    while (v) { b++; v >>= 1; }
    return (int)((i - 1) * 32) + b;
}

static int A113738_cmp(const uint32_t *x, const uint32_t *y, size_t W) {
    for (size_t i = W; i > 0; i--) {
        if (x[i - 1] != y[i - 1]) return x[i - 1] < y[i - 1] ? -1 : 1;
    }
    return 0;
}

static void A113738_sub(uint32_t *x, const uint32_t *y, size_t W) {
    uint64_t borrow = 0;
    for (size_t i = 0; i < W; i++) {
        uint64_t d = (uint64_t)x[i] - y[i] - borrow;
        x[i] = (uint32_t)d;
        borrow = (d >> 63) & 1;
    }
}

static void A113738_shr1(uint32_t *x, size_t W) {
    for (size_t i = 0; i < W; i++) {
        x[i] = (x[i] >> 1) | (i + 1 < W ? (x[i + 1] << 31) : 0);
    }
}

/* x := 2*x + add, with full carry propagation */
static void A113738_mul2add(uint32_t *x, size_t W, uint32_t add) {
    uint64_t c = add;
    for (size_t i = 0; i < W; i++) {
        uint64_t v = ((uint64_t)x[i] << 1) + c;
        x[i] = (uint32_t)v;
        c = v >> 32;
    }
}

static bool A113738_iszero(const uint32_t *x, size_t W) {
    for (size_t i = 0; i < W; i++) if (x[i]) return false;
    return true;
}

/* a := a mod b, quotient bits (MSB first, stripped) into qb; returns count */
static size_t A113738_divmod(uint32_t *a, const uint32_t *b, size_t W,
                             uint32_t *t, unsigned char *qb) {
    if (A113738_cmp(a, b, W) < 0) return 0;
    int k = A113738_bitlen(a, W) - A113738_bitlen(b, W);
    for (size_t i = 0; i < W; i++) t[i] = 0;
    size_t ws = (size_t)k / 32;
    int bs = k % 32;
    for (size_t i = 0; i + ws < W; i++) {
        if (b[i] == 0) continue;
        uint64_t v = (uint64_t)b[i] << bs;
        t[i + ws] |= (uint32_t)v;
        if (i + ws + 1 < W) t[i + ws + 1] |= (uint32_t)(v >> 32);
    }
    size_t cnt = 0;
    bool started = false;
    for (int j = k; j >= 0; j--) {
        unsigned char bit = 0;
        if (A113738_cmp(a, t, W) >= 0) { A113738_sub(a, t, W); bit = 1; }
        if (bit) started = true;
        if (started) qb[cnt++] = bit;
        A113738_shr1(t, W);
    }
    return cnt;
}

static seq_t *A113738_cache = NULL;
static size_t A113738_len = 0;

static void A113738_build(size_t M) {
    /* A083952 terms 0..M */
    unsigned char *an = (unsigned char *)malloc(M + 1);
    int64_t *bn = (int64_t *)malloc((M + 1) * sizeof(int64_t));
    an[0] = 1; bn[0] = 1;
    for (size_t i = 1; i <= M; i++) {
        __int128 S = 0;
        for (size_t k = 1; k < i; k++) S += (__int128)bn[k] * (__int128)bn[i - k];
        an[i] = (S & 1) ? 1 : 2;
        __int128 diff = (__int128)an[i] - S;
        bn[i] = (int64_t)(diff >> 1);
    }
    size_t W = (M + 2) / 32 + 4;
    uint32_t *a1 = (uint32_t *)calloc(W, 4), *b1 = (uint32_t *)calloc(W, 4);
    uint32_t *a2 = (uint32_t *)calloc(W, 4), *b2 = (uint32_t *)calloc(W, 4);
    uint32_t *t = (uint32_t *)calloc(W, 4);
    unsigned char *q1 = (unsigned char *)malloc(M + 200);
    unsigned char *q2 = (unsigned char *)malloc(M + 200);
    /* a1 = Sum_{i<=M} an[i] * 2^(M-i); constant ~ a1 / 2^(M+1) */
    for (size_t i = 0; i <= M; i++) A113738_mul2add(a1, W, an[i]);
    /* a2 = a1 + 2 (upper bound) */
    for (size_t i = 0; i < W; i++) a2[i] = a1[i];
    {
        uint64_t c = 2;
        for (size_t i = 0; i < W && c; i++) {
            uint64_t v = (uint64_t)a2[i] + c;
            a2[i] = (uint32_t)v;
            c = v >> 32;
        }
    }
    b1[(M + 1) / 32] = (uint32_t)1 << ((M + 1) % 32);
    for (size_t i = 0; i < W; i++) b2[i] = b1[i];

    size_t cap = M + 8;
    seq_t *res = mem_new(seq_t, cap);
    size_t cnt = 0;
    while (cnt < cap) {
        size_t n1 = A113738_divmod(a1, b1, W, t, q1);
        size_t n2 = A113738_divmod(a2, b2, W, t, q2);
        if (n1 != n2) break;
        bool same = true;
        for (size_t i = 0; i < n1; i++) if (q1[i] != q2[i]) { same = false; break; }
        if (!same) break;
        if (A113738_iszero(a1, W) || A113738_iszero(a2, W)) break;
        seq_t v = 0;
        for (size_t i = 0; i < n1; i++) { v = v * 2; if (q1[i]) v = v + 1; }
        res[cnt++] = v;
        uint32_t *tmp;
        tmp = a1; a1 = b1; b1 = tmp;
        tmp = a2; a2 = b2; b2 = tmp;
    }
    free(an); free(bn); free(a1); free(b1); free(a2); free(b2); free(t); free(q1); free(q2);
    if (A113738_cache) mem_free(A113738_cache);
    A113738_cache = res;
    A113738_len = cnt;
}

seq_t a(idx_t n) {
    size_t M = 4 * ((size_t)n + 1) + 200;
    while (n >= A113738_len) {
        A113738_build(M);
        M *= 2;
    }
    return A113738_cache[n];
}
