/*
 * A260239  Consider the 2^n values of A147562(i)/i^2 for 2^n <= i < 2^(n+1);
 *          a(n) = value of i where this quantity is minimized.
 * https://oeis.org/A260239
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1, a(1) = 3; for n >= 2, a(n) is whichever of c1 =
 *            2*a(n-1)-1 and c2 = 2*a(n-1)+1 gives the smaller A147562(c)/c^2
 *            (the smaller i on a tie), using the OEIS comment that a(n) =
 *            2*a(n-1) +- 1. With S(m) = Sum_{k=0..m-1} 3^popcount(k),
 *            A147562(m) = (4*S(m)-1)/3 for m >= 1, and S(2m) = 4*S(m),...
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 63, u128 n <= 127,
 *            big any n
 * Validated: full, pass, 292 terms through n = 291 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static void bn_zero(uint32_t *x, size_t L) { memset(x, 0, L * sizeof(uint32_t)); }
static void bn_copy(uint32_t *d, const uint32_t *s, size_t L) { memcpy(d, s, L * sizeof(uint32_t)); }

static void bn_add(uint32_t *x, const uint32_t *y, size_t L)
{
    uint64_t c = 0;
    for (size_t i = 0; i < L; i++) {
        c += (uint64_t)x[i] + y[i];
        x[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void bn_mul_small(uint32_t *x, uint32_t k, size_t L)
{
    uint64_t c = 0;
    for (size_t i = 0; i < L; i++) {
        c += (uint64_t)x[i] * k;
        x[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void bn_add_small(uint32_t *x, uint32_t k, size_t L)
{
    uint64_t c = k;
    for (size_t i = 0; i < L && c; i++) {
        c += x[i];
        x[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void bn_sub_small(uint32_t *x, uint32_t k, size_t L)
{
    uint64_t b = k;
    for (size_t i = 0; i < L && b; i++) {
        uint64_t v = x[i];
        if (v >= b) { x[i] = (uint32_t)(v - b); b = 0; }
        else { x[i] = (uint32_t)((v + ((uint64_t)1 << 32)) - b); b = 1; }
    }
}

static void bn_mul(uint32_t *r, const uint32_t *x, const uint32_t *y, size_t L)
{
    bn_zero(r, L);
    for (size_t i = 0; i < L; i++) {
        if (!x[i]) continue;
        uint64_t c = 0;
        for (size_t j = 0; i + j < L; j++) {
            c += (uint64_t)x[i] * y[j] + r[i + j];
            r[i + j] = (uint32_t)c;
            c >>= 32;
        }
    }
}

static int bn_cmp(const uint32_t *x, const uint32_t *y, size_t L)
{
    for (size_t i = L; i-- > 0;) {
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    }
    return 0;
}

static int bn_bit(const uint32_t *x, size_t i) { return (int)((x[i >> 5] >> (i & 31)) & 1u); }

static size_t bn_bitlen(const uint32_t *x, size_t L)
{
    for (size_t i = L; i-- > 0;) {
        if (x[i]) {
            size_t b = 32;
            while (!((x[i] >> (b - 1)) & 1u)) b--;
            return i * 32 + b;
        }
    }
    return 0;
}

static unsigned bn_popcount(const uint32_t *x, size_t L)
{
    unsigned c = 0;
    for (size_t i = 0; i < L; i++) c += (unsigned)__builtin_popcount(x[i]);
    return c;
}

/* S(m) = Sum_{k=0..m-1} 3^popcount(k), into S; P is scratch */
static void bn_S(uint32_t *S, uint32_t *P, const uint32_t *m, size_t L)
{
    bn_zero(S, L);
    bn_zero(P, L);
    P[0] = 1;
    size_t bl = bn_bitlen(m, L);
    for (size_t i = bl; i-- > 0;) {
        bn_mul_small(S, 4, L);
        if (bn_bit(m, i)) {
            bn_add(S, P, L);
            bn_mul_small(P, 3, L);
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)3;

    size_t L = (size_t)((4 * (n + 4) + 96) / 32);
    uint32_t *buf = (uint32_t *)calloc(L * 10, sizeof(uint32_t));
    uint32_t *cur = buf, *c1 = buf + L, *S = buf + 2 * L, *P = buf + 3 * L;
    uint32_t *t1 = buf + 4 * L, *t2 = buf + 5 * L, *lhs = buf + 6 * L;
    uint32_t *q = buf + 7 * L, *csq = buf + 8 * L, *rhs = buf + 9 * L;

    cur[0] = 3;
    for (idx_t k = 2; k <= n; k++) {
        bn_copy(c1, cur, L);
        bn_mul_small(c1, 2, L);
        bn_sub_small(c1, 1, L);

        bn_S(S, P, c1, L);
        bn_copy(t1, S, L);
        bn_mul_small(t1, 4, L);
        bn_sub_small(t1, 1, L);
        bn_copy(t2, cur, L);
        bn_mul_small(t2, 2, L);
        bn_mul(lhs, t1, t2, L);

        unsigned p1 = bn_popcount(c1, L), p0 = bn_popcount(cur, L);
        bn_zero(q, L); q[0] = 1;
        for (unsigned i = 0; i < p1; i++) bn_mul_small(q, 3, L);
        bn_zero(t1, L); t1[0] = 1;
        for (unsigned i = 0; i < p0; i++) bn_mul_small(t1, 3, L);
        bn_add(q, t1, L);
        bn_mul(csq, c1, c1, L);
        bn_mul(rhs, q, csq, L);

        if (bn_cmp(lhs, rhs, L) <= 0) {
            bn_copy(cur, c1, L);
        } else {
            bn_mul_small(cur, 2, L);
            bn_add_small(cur, 1, L);
        }
    }

    seq_t res = 0;
    size_t bl = bn_bitlen(cur, L);
    for (size_t i = bl; i-- > 0;) {
        res += res;
        if (bn_bit(cur, i)) res += 1;
    }
    free(buf);
    return res;
}
