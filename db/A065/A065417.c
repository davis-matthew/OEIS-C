/*
 * A065417  Exponents in expansion of rank-2 Artin constant
 *          product(1-1/(p^3-p^2), p=prime) as a product zeta(n)^(-a(n)).
 * https://oeis.org/A065417
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   n*a(n) = Sum_{d|n} mu(n/d)*(s(d) - 1), where s(m) = s(m-1) +
 *            s(m-3), s(0) = 3, s(1) = 1, s(2) = 1 (power sums of the inverse
 *            roots of 1-x-x^3); this is the inverse Euler transform of
 *            A078012, g.f. (1-x)/(1-x-x^3)
 * Range:     u8 n <= 22, u16 n <= 38, u32 n <= 69, u64 n <= 128,
 *            u128 n <= 246, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef struct { unsigned __int128 lo; uint64_t hi; } A065417_w192;

static A065417_w192 A065417_add(A065417_w192 x, A065417_w192 y)
{
    A065417_w192 r;
    r.lo = x.lo + y.lo;
    r.hi = x.hi + y.hi + (uint64_t)(r.lo < x.lo ? 1 : 0);
    return r;
}

static A065417_w192 A065417_sub(A065417_w192 x, A065417_w192 y)
{
    A065417_w192 r;
    r.lo = x.lo - y.lo;
    r.hi = x.hi - y.hi - (uint64_t)(x.lo < y.lo ? 1 : 0);
    return r;
}

static int A065417_mu(uint64_t m)
{
    int r = 1;
    uint64_t p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

static bool A065417_is_bignum(void)
{
    seq_t x = (seq_t)1;
    int i;
    for (i = 0; i < 140; i++) {
        x <<= 1;
        if (x == 0) return false;
    }
    return true;
}

/* fixed-width cache */
static A065417_w192 *A065417_sw = NULL;
static size_t A065417_sw_len = 0;

static void A065417_ext_w(size_t n)
{
    if (n < A065417_sw_len) return;
    size_t N = n + 1;
    if (N < 2 * A065417_sw_len) N = 2 * A065417_sw_len;
    if (N < 16) N = 16;
    A065417_w192 *t = (A065417_w192 *)realloc(A065417_sw, N * sizeof(A065417_w192));
    if (!t) abort();
    A065417_sw = t;
    size_t i;
    for (i = A065417_sw_len; i < N; i++) {
        if (i == 0) { t[i].lo = 3; t[i].hi = 0; }
        else if (i < 3) { t[i].lo = 1; t[i].hi = 0; }
        else t[i] = A065417_add(t[i - 1], t[i - 3]);
    }
    A065417_sw_len = N;
}

/* bignum cache */
static seq_t *A065417_sb = NULL;
static size_t A065417_sb_len = 0;

static void A065417_ext_b(size_t n)
{
    if (n < A065417_sb_len) return;
    size_t N = n + 1;
    if (N < 2 * A065417_sb_len) N = 2 * A065417_sb_len;
    if (N < 16) N = 16;
    seq_t *t = mem_new(seq_t, N);
    size_t i;
    for (i = 0; i < A065417_sb_len; i++) t[i] = A065417_sb[i];
    for (i = A065417_sb_len; i < N; i++) {
        if (i == 0) t[i] = (seq_t)3;
        else if (i < 3) t[i] = (seq_t)1;
        else t[i] = t[i - 1] + t[i - 3];
    }
    if (A065417_sb) mem_free(A065417_sb);
    A065417_sb = t;
    A065417_sb_len = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    size_t d;

    if (A065417_is_bignum()) {
        A065417_ext_b(N);
        seq_t pos = (seq_t)0, neg = (seq_t)0;
        for (d = 1; d <= N; d++) {
            if (N % d) continue;
            int m = A065417_mu((uint64_t)(N / d));
            if (m > 0) pos += A065417_sb[d] - 1;
            else if (m < 0) neg += A065417_sb[d] - 1;
        }
        return (pos - neg) / (seq_t)n;
    }

    A065417_ext_w(N);
    A065417_w192 S; S.lo = 0; S.hi = 0;
    A065417_w192 one; one.lo = 1; one.hi = 0;
    for (d = 1; d <= N; d++) {
        if (N % d) continue;
        int m = A065417_mu((uint64_t)(N / d));
        if (m > 0) S = A065417_sub(A065417_add(S, A065417_sw[d]), one);
        else if (m < 0) S = A065417_add(A065417_sub(S, A065417_sw[d]), one);
    }
    unsigned e = 0;
    uint64_t q = (uint64_t)n;
    while ((q & 1) == 0) { q >>= 1; e++; }
    unsigned __int128 v = S.lo;
    if (e > 0) v = (S.lo >> e) | ((unsigned __int128)S.hi << (128 - e));
    unsigned __int128 Q = (unsigned __int128)q, inv = Q;
    int it;
    for (it = 0; it < 8; it++) inv *= (unsigned __int128)2 - Q * inv;
    v *= inv;
    uint64_t lo64 = (uint64_t)v, hi64 = (uint64_t)(v >> 64);
    seq_t K = (seq_t)4294967296ULL;
    seq_t res = (seq_t)hi64 * K * K + (seq_t)lo64;
    return res;
}
