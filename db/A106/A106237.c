/*
 * A106237  Triangle of the numbers of different forests with m trees having
 *          distinct orders.
 * https://oeis.org/A106237
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   with n = N(N-1)/2 + m, 1<=m<=N, a(n) = number of forests of m
 *            trees with total N nodes and pairwise distinct orders = sum over
 *            sets of m distinct part sizes i_1<...<i_m with sum N of Product
 *            A000055(i_k). Computed by a DP over part sizes
 * Range:     u8 n <= 66, u16 n <= 153, u32 n <= 406, u64 n <= 1275,
 *            u128 n <= 4278, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A055_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static int A055_width_bits(void)
{
    seq_t x = 1;
    int w = 0;
    do {
        x = (seq_t)(x * 2u);
        w++;
    } while (x != 0 && w < 300);
    return w;
}

#define A055_BL 16
typedef struct { uint32_t v[A055_BL]; } A055_bnum_t;

static void A055_bn_zero(A055_bnum_t *a) { memset(a->v, 0, sizeof a->v); }
static void A055_bn_set(A055_bnum_t *a, uint32_t x) { A055_bn_zero(a); a->v[0] = x; }

static void A055_bn_add(A055_bnum_t *a, const A055_bnum_t *b)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < A055_BL; i++) {
        c += (uint64_t)a->v[i] + b->v[i];
        a->v[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void A055_bn_sub(A055_bnum_t *a, const A055_bnum_t *b)
{
    uint64_t br = 0;
    int i;
    for (i = 0; i < A055_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] - b->v[i] - br;
        a->v[i] = (uint32_t)t;
        br = (t >> 63) & 1;
    }
}

static void A055_bn_mul(A055_bnum_t *c, const A055_bnum_t *a, const A055_bnum_t *b)
{
    A055_bnum_t r;
    int i, j;
    A055_bn_zero(&r);
    for (i = 0; i < A055_BL; i++) {
        uint64_t carry = 0;
        if (a->v[i] == 0) continue;
        for (j = 0; i + j < A055_BL; j++) {
            uint64_t t = (uint64_t)a->v[i] * b->v[j] + r.v[i + j] + carry;
            r.v[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
    }
    *c = r;
}

static void A055_bn_muls(A055_bnum_t *a, uint32_t m)
{
    uint64_t carry = 0;
    int i;
    for (i = 0; i < A055_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] * m + carry;
        a->v[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A055_bn_divs(A055_bnum_t *a, uint32_t d)
{
    uint64_t rem = 0;
    int i;
    for (i = A055_BL - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a->v[i];
        a->v[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static seq_t A055_bn_to_seq(const A055_bnum_t *a)
{
    seq_t res = 0;
    int i, b;
    for (i = A055_BL - 1; i >= 0; i--)
        for (b = 3; b >= 0; b--)
            res = (seq_t)(res * 256u + (unsigned)((a->v[i] >> (8 * b)) & 255u));
    return res;
}

static seq_t A055_a_fixed(idx_t n)
{
    size_t N = (size_t)n, m, k, d, i;
    A055_bnum_t *r = (A055_bnum_t *)malloc((N + 2) * sizeof(A055_bnum_t));
    A055_bnum_t *s = (A055_bnum_t *)malloc((N + 2) * sizeof(A055_bnum_t));
    A055_bnum_t acc, t, h;
    seq_t out;

    A055_bn_zero(&r[0]);
    A055_bn_zero(&s[0]);
    A055_bn_set(&r[1], 1);
    A055_bn_set(&s[1], 1);
    for (m = 1; m < N; m++) {
        A055_bn_zero(&acc);
        for (k = 1; k <= m; k++) {
            A055_bn_mul(&t, &s[k], &r[m + 1 - k]);
            A055_bn_add(&acc, &t);
        }
        A055_bn_divs(&acc, (uint32_t)m);
        r[m + 1] = acc;
        A055_bn_zero(&s[m + 1]);
        for (d = 1; d <= m + 1; d++)
            if ((m + 1) % d == 0) {
                t = r[d];
                A055_bn_muls(&t, (uint32_t)d);
                A055_bn_add(&s[m + 1], &t);
            }
    }
    acc = r[N];
    for (i = 1; 2 * i <= N; i++) {
        A055_bn_mul(&t, &r[i], &r[N - i]);
        A055_bn_sub(&acc, &t);
    }
    if (N % 2 == 0) {
        A055_bnum_t one;
        h = r[N / 2];
        A055_bn_set(&one, 1);
        t = h;
        A055_bn_add(&t, &one);
        A055_bn_mul(&t, &t, &h);
        A055_bn_divs(&t, 2);
        A055_bn_add(&acc, &t);
    }
    out = A055_bn_to_seq(&acc);
    free(r);
    free(s);
    return out;
}

static seq_t *A055_R = 0, *A055_S = 0;
static size_t A055_cap = 0, A055_have = 0;

static void A055_ensure(size_t n)
{
    size_t i, m, k, d;
    if (n + 1 > A055_cap) {
        size_t nc = A055_cap * 2;
        seq_t *R2, *S2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 64) nc = 64;
        R2 = A055_alloc_series(nc);
        S2 = A055_alloc_series(nc);
        for (i = 0; i < nc; i++) { R2[i] = 0; S2[i] = 0; }
        for (i = 0; i <= A055_have && i < A055_cap; i++) { R2[i] = A055_R[i]; S2[i] = A055_S[i]; }
        A055_R = R2;
        A055_S = S2;
        A055_cap = nc;
        if (A055_have == 0) {
            A055_R[1] = 1;
            A055_S[1] = 1;
            A055_have = 1;
        }
    }
    while (A055_have < n) {
        seq_t acc = 0, sm = 0;
        m = A055_have;
        for (k = 1; k <= m; k++)
            acc += A055_S[k] * A055_R[m + 1 - k];
        acc /= (seq_t)m;
        A055_R[m + 1] = acc;
        k = m + 1;
        for (d = 1; d * d <= k; d++)
            if (k % d == 0) {
                size_t e = k / d;
                sm += A055_R[d] * (seq_t)d;
                if (e != d) sm += A055_R[e] * (seq_t)e;
            }
        A055_S[m + 1] = sm;
        A055_have = m + 1;
    }
}

static seq_t A055_a_big(idx_t n)
{
    size_t N = (size_t)n, i;
    seq_t res;
    A055_ensure(N);
    res = A055_R[N];
    if (N % 2 == 0) {
        seq_t h = A055_R[N / 2];
        res += h * (h + 1) / 2;
    }
    for (i = 1; 2 * i <= N; i++)
        res -= A055_R[i] * A055_R[N - i];
    return res;
}

static seq_t A000055_a(idx_t n)
{
    static int w = -1;
    if (n == 0) return 1;
    if (w < 0) w = A055_width_bits();
    if (w >= 300) return A055_a_big(n);
    if (n > (idx_t)(w + 30)) return 0;
    return A055_a_fixed(n);
}

seq_t a(idx_t n)
{
    size_t N = 1, m, i, j, s, W;
    seq_t *t, *dp, res;
    while ((idx_t)N * ((idx_t)N + 1) / 2 < n) N++;
    m = (size_t)(n - (idx_t)N * ((idx_t)N - 1) / 2);
    W = N + 1;
    t = mem_new(seq_t, N + 1);
    dp = mem_new(seq_t, (m + 1) * W);
    for (i = 1; i <= N; i++) t[i] = A000055_a((idx_t)i);
    dp[0] = 1;
    for (i = 1; i <= N; i++) {
        for (j = m; j >= 1; j--) {
            for (s = 0; s + i <= N; s++) {
                seq_t v = dp[(j - 1) * W + s];
                if (v == 0) continue;
                dp[j * W + s + i] += v * t[i];
            }
        }
    }
    res = dp[m * W + N];
    mem_free(t);
    mem_free(dp);
    return res;
}
