/*
 * A035052  Number of sets of rooted connected graphs where every block is a
 *          complete graph.
 * https://oeis.org/A035052
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Prod_{k>=1} (1-x^k)^(-A007563(k)), i.e. Euler
 *            transform of A007563; a(0) = 1
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 19, u64 n <= 35, u128 n <= 67,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static bool A035052_fixed(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0) return true;
    }
    return false;
}

static seq_t *A007563_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A007563_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static void A007563_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static uint64_t A007563_small_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

/* P(x) *= (1-x^k)^(-m), truncated to len coefficients */
static void A007563_mulin(seq_t *P, idx_t len, idx_t k, seq_t m, seq_t *coef)
{
    idx_t T, t, j;
    if (m == 0) return;
    T = (len - 1) / k;
    coef[0] = 1;
    for (t = 0; t < T; t++) {
        uint64_t d = (uint64_t)t + 1;
        uint64_t r = (uint64_t)(long long)(coef[t] % d);
        uint64_t g = A007563_small_gcd(r, d);
        uint64_t dd = d / g;
        seq_t q = (m + t) / dd;
        coef[t + 1] = (coef[t] / g) * q;
    }
    for (j = len; j-- > 0;) {
        seq_t s = P[j];
        for (t = 1; t * k <= j; t++)
            s += coef[t] * P[j - t * k];
        P[j] = s;
    }
}

static seq_t A007563_fixed_a(idx_t n)
{
    seq_t *A, *B, *PA, *PB, *coef, res;
    idx_t K, len = n + 1;
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (n > 140) return 0;
    A = A007563_alloc_zero(len); B = A007563_alloc_zero(len);
    PA = A007563_alloc_zero(len); PB = A007563_alloc_zero(len); coef = A007563_alloc_zero(len);
    A[1] = 1; PA[0] = 1; PB[0] = 1;
    for (K = 1; K + 1 <= n; K++) {
        A007563_mulin(PA, n, K, A[K], coef);
        B[K] = PA[K];
        A007563_mulin(PB, n, K, B[K], coef);
        A[K + 1] = PB[K];
    }
    res = A[n];
    A007563_release(A, len); A007563_release(B, len); A007563_release(PA, len);
    A007563_release(PB, len); A007563_release(coef, len);
    return res;
}

static seq_t *A007563_BA = 0, *A007563_BB = 0, *A007563_CA = 0, *A007563_CB = 0;
static idx_t A007563_BL = 0, A007563_BCAP = 0;

static seq_t A007563_big_a(idx_t n)
{
    if (A007563_BL == 0) {
        A007563_BCAP = 16;
        A007563_BA = A007563_alloc_zero(A007563_BCAP); A007563_BB = A007563_alloc_zero(A007563_BCAP);
        A007563_CA = A007563_alloc_zero(A007563_BCAP); A007563_CB = A007563_alloc_zero(A007563_BCAP);
        A007563_BA[0] = 0; A007563_BA[1] = 1; A007563_BB[0] = 1;
        A007563_BL = 1;
    }
    while (A007563_BL < n) {
        idx_t K = A007563_BL, d, j;
        seq_t s;
        if (K + 2 > A007563_BCAP) {
            idx_t nc = A007563_BCAP * 2;
            while (K + 2 > nc) nc *= 2;
            A007563_BA = A007563_grow_zero(A007563_BA, A007563_BCAP, nc);
            A007563_BB = A007563_grow_zero(A007563_BB, A007563_BCAP, nc);
            A007563_CA = A007563_grow_zero(A007563_CA, A007563_BCAP, nc);
            A007563_CB = A007563_grow_zero(A007563_CB, A007563_BCAP, nc);
            A007563_BCAP = nc;
        }
        s = 0;
        for (d = 1; d * d <= K; d++)
            if (K % d == 0) {
                idx_t e = K / d;
                s += A007563_BA[d] * d;
                if (e != d) s += A007563_BA[e] * e;
            }
        A007563_CA[K] = s;
        s = 0;
        for (j = 1; j <= K; j++) s += A007563_CA[j] * A007563_BB[K - j];
        A007563_BB[K] = s / K;
        s = 0;
        for (d = 1; d * d <= K; d++)
            if (K % d == 0) {
                idx_t e = K / d;
                s += A007563_BB[d] * d;
                if (e != d) s += A007563_BB[e] * e;
            }
        A007563_CB[K] = s;
        s = 0;
        for (j = 1; j <= K; j++) s += A007563_CB[j] * A007563_BA[K - j + 1];
        A007563_BA[K + 1] = s / K;
        A007563_BL++;
    }
    return A007563_BA[n];
}

static seq_t A007563_a(idx_t n)
{
    if (A035052_fixed()) return A007563_fixed_a(n);
    return A007563_big_a(n);
}

seq_t a(idx_t n)
{
    seq_t *P, *coef, res;
    idx_t k, len = n + 1;
    if (n == 0) return 1;
    if (A035052_fixed() && n > 140) return 0;
    P = A007563_alloc_zero(len);
    coef = A007563_alloc_zero(len);
    P[0] = 1;
    for (k = 1; k <= n; k++) {
        seq_t m = A007563_a(k);
        A007563_mulin(P, len, k, m, coef);
    }
    res = P[n];
    A007563_release(P, len);
    A007563_release(coef, len);
    return res;
}
