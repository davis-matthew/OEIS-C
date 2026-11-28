/*
 * A144520  a(n) = A000055(n) - 1.
 * https://oeis.org/A144520
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000055(n) - 1, where A000055(n) = A000081(n) -
 *            Sum_{1<=i<=j, i+j=n} A000081(i)*A000081(j) + [n
 *            even]*binomial(A000081(n/2)+1, 2), A000055(0) = 1; A000081: r(1)
 *            = 1, r(m+1) = (1/m)*Sum_{k=1..m} s(k)*r(m+1-k), s(k) = Sum_{d|k}
 *            d*r(d)
 * Range:     u8 n <= 11, u16 n <= 17, u32 n <= 28, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 33 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *t55_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static int t55_width_bits(void)
{
    seq_t x = 1;
    int w = 0;
    do {
        x = (seq_t)(x * 2u);
        w++;
    } while (x != 0 && w < 300);
    return w;
}

#define T55_BL 16
typedef struct { uint32_t v[T55_BL]; } t55_bnum_t;

static void t55_bn_zero(t55_bnum_t *a) { memset(a->v, 0, sizeof a->v); }
static void t55_bn_set(t55_bnum_t *a, uint32_t x) { t55_bn_zero(a); a->v[0] = x; }

static void t55_bn_add(t55_bnum_t *a, const t55_bnum_t *b)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < T55_BL; i++) {
        c += (uint64_t)a->v[i] + b->v[i];
        a->v[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void t55_bn_sub(t55_bnum_t *a, const t55_bnum_t *b)
{
    uint64_t br = 0;
    int i;
    for (i = 0; i < T55_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] - b->v[i] - br;
        a->v[i] = (uint32_t)t;
        br = (t >> 63) & 1;
    }
}

static void t55_bn_mul(t55_bnum_t *c, const t55_bnum_t *a, const t55_bnum_t *b)
{
    t55_bnum_t r;
    int i, j;
    t55_bn_zero(&r);
    for (i = 0; i < T55_BL; i++) {
        uint64_t carry = 0;
        if (a->v[i] == 0) continue;
        for (j = 0; i + j < T55_BL; j++) {
            uint64_t t = (uint64_t)a->v[i] * b->v[j] + r.v[i + j] + carry;
            r.v[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
    }
    *c = r;
}

static void t55_bn_muls(t55_bnum_t *a, uint32_t m)
{
    uint64_t carry = 0;
    int i;
    for (i = 0; i < T55_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] * m + carry;
        a->v[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void t55_bn_divs(t55_bnum_t *a, uint32_t d)
{
    uint64_t rem = 0;
    int i;
    for (i = T55_BL - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a->v[i];
        a->v[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static seq_t t55_bn_to_seq(const t55_bnum_t *a)
{
    seq_t res = 0;
    int i, b;
    for (i = T55_BL - 1; i >= 0; i--)
        for (b = 3; b >= 0; b--)
            res = (seq_t)(res * 256u + (unsigned)((a->v[i] >> (8 * b)) & 255u));
    return res;
}

static seq_t t55_a_fixed(idx_t n)
{
    size_t N = (size_t)n, m, k, d, i;
    t55_bnum_t *r = (t55_bnum_t *)malloc((N + 2) * sizeof(t55_bnum_t));
    t55_bnum_t *s = (t55_bnum_t *)malloc((N + 2) * sizeof(t55_bnum_t));
    t55_bnum_t acc, t, h;
    seq_t out;

    t55_bn_zero(&r[0]);
    t55_bn_zero(&s[0]);
    t55_bn_set(&r[1], 1);
    t55_bn_set(&s[1], 1);
    for (m = 1; m < N; m++) {
        t55_bn_zero(&acc);
        for (k = 1; k <= m; k++) {
            t55_bn_mul(&t, &s[k], &r[m + 1 - k]);
            t55_bn_add(&acc, &t);
        }
        t55_bn_divs(&acc, (uint32_t)m);
        r[m + 1] = acc;
        t55_bn_zero(&s[m + 1]);
        for (d = 1; d <= m + 1; d++)
            if ((m + 1) % d == 0) {
                t = r[d];
                t55_bn_muls(&t, (uint32_t)d);
                t55_bn_add(&s[m + 1], &t);
            }
    }
    acc = r[N];
    for (i = 1; 2 * i <= N; i++) {
        t55_bn_mul(&t, &r[i], &r[N - i]);
        t55_bn_sub(&acc, &t);
    }
    if (N % 2 == 0) {
        t55_bnum_t one;
        h = r[N / 2];
        t55_bn_set(&one, 1);
        t = h;
        t55_bn_add(&t, &one);
        t55_bn_mul(&t, &t, &h);
        t55_bn_divs(&t, 2);
        t55_bn_add(&acc, &t);
    }
    out = t55_bn_to_seq(&acc);
    free(r);
    free(s);
    return out;
}

static seq_t *t55_R = 0, *t55_S = 0;
static size_t t55_cap = 0, t55_have = 0;

static void t55_ensure(size_t n)
{
    size_t i, m, k, d;
    if (n + 1 > t55_cap) {
        size_t nc = t55_cap * 2;
        seq_t *R2, *S2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 64) nc = 64;
        R2 = t55_alloc_series(nc);
        S2 = t55_alloc_series(nc);
        for (i = 0; i < nc; i++) { R2[i] = 0; S2[i] = 0; }
        for (i = 0; i <= t55_have && i < t55_cap; i++) { R2[i] = t55_R[i]; S2[i] = t55_S[i]; }
        t55_R = R2;
        t55_S = S2;
        t55_cap = nc;
        if (t55_have == 0) {
            t55_R[1] = 1;
            t55_S[1] = 1;
            t55_have = 1;
        }
    }
    while (t55_have < n) {
        seq_t acc = 0, sm = 0;
        m = t55_have;
        for (k = 1; k <= m; k++)
            acc += t55_S[k] * t55_R[m + 1 - k];
        acc /= (seq_t)m;
        t55_R[m + 1] = acc;
        k = m + 1;
        for (d = 1; d * d <= k; d++)
            if (k % d == 0) {
                size_t e = k / d;
                sm += t55_R[d] * (seq_t)d;
                if (e != d) sm += t55_R[e] * (seq_t)e;
            }
        t55_S[m + 1] = sm;
        t55_have = m + 1;
    }
}

static seq_t t55_a_big(idx_t n)
{
    size_t N = (size_t)n, i;
    seq_t res;
    t55_ensure(N);
    res = t55_R[N];
    if (N % 2 == 0) {
        seq_t h = t55_R[N / 2];
        res += h * (h + 1) / 2;
    }
    for (i = 1; 2 * i <= N; i++)
        res -= t55_R[i] * t55_R[N - i];
    return res;
}

static seq_t A000055_a(idx_t n)
{
    static int w = -1;
    if (n == 0) return 1;
    if (w < 0) w = t55_width_bits();
    if (w >= 300) return t55_a_big(n);
    if (n > (idx_t)(w + 30)) return 0;
    return t55_a_fixed(n);
}

seq_t a(idx_t n)
{
    return A000055_a(n) - 1;
}
