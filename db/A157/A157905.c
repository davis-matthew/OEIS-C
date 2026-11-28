/*
 * A157905  Triangle read by rows, T(n,k) = A000055(n-k) * (A157904 *
 *          0^(n-k)).
 * https://oeis.org/A157905
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A000055(n-k)*d(k), where d = A157904: d(0)=1, d(m+1) =
 *            Sum_{k=0..m} A000055(m-k)*d(k) (row sum of row m); triangle read
 *            by rows, a(n) = T(r,k) with n = r(r+1)/2 + k
 * Range:     u8 n <= 53, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *p55_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static int p55_width_bits(void)
{
    seq_t x = 1;
    int w = 0;
    do {
        x = (seq_t)(x * 2u);
        w++;
    } while (x != 0 && w < 300);
    return w;
}

#define P55_BL 16
typedef struct { uint32_t v[P55_BL]; } p55_bnum_t;

static void p55_bn_zero(p55_bnum_t *a) { memset(a->v, 0, sizeof a->v); }
static void p55_bn_set(p55_bnum_t *a, uint32_t x) { p55_bn_zero(a); a->v[0] = x; }

static void p55_bn_add(p55_bnum_t *a, const p55_bnum_t *b)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < P55_BL; i++) {
        c += (uint64_t)a->v[i] + b->v[i];
        a->v[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void p55_bn_sub(p55_bnum_t *a, const p55_bnum_t *b)
{
    uint64_t br = 0;
    int i;
    for (i = 0; i < P55_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] - b->v[i] - br;
        a->v[i] = (uint32_t)t;
        br = (t >> 63) & 1;
    }
}

static void p55_bn_mul(p55_bnum_t *c, const p55_bnum_t *a, const p55_bnum_t *b)
{
    p55_bnum_t r;
    int i, j;
    p55_bn_zero(&r);
    for (i = 0; i < P55_BL; i++) {
        uint64_t carry = 0;
        if (a->v[i] == 0) continue;
        for (j = 0; i + j < P55_BL; j++) {
            uint64_t t = (uint64_t)a->v[i] * b->v[j] + r.v[i + j] + carry;
            r.v[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
    }
    *c = r;
}

static void p55_bn_muls(p55_bnum_t *a, uint32_t m)
{
    uint64_t carry = 0;
    int i;
    for (i = 0; i < P55_BL; i++) {
        uint64_t t = (uint64_t)a->v[i] * m + carry;
        a->v[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void p55_bn_divs(p55_bnum_t *a, uint32_t d)
{
    uint64_t rem = 0;
    int i;
    for (i = P55_BL - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a->v[i];
        a->v[i] = (uint32_t)(cur / d);
        rem = cur % d;
    }
}

static seq_t p55_bn_to_seq(const p55_bnum_t *a)
{
    seq_t res = 0;
    int i, b;
    for (i = P55_BL - 1; i >= 0; i--)
        for (b = 3; b >= 0; b--)
            res = (seq_t)(res * 256u + (unsigned)((a->v[i] >> (8 * b)) & 255u));
    return res;
}

static seq_t p55_a_fixed(idx_t n)
{
    size_t N = (size_t)n, m, k, d, i;
    p55_bnum_t *r = (p55_bnum_t *)malloc((N + 2) * sizeof(p55_bnum_t));
    p55_bnum_t *s = (p55_bnum_t *)malloc((N + 2) * sizeof(p55_bnum_t));
    p55_bnum_t acc, t, h;
    seq_t out;

    p55_bn_zero(&r[0]);
    p55_bn_zero(&s[0]);
    p55_bn_set(&r[1], 1);
    p55_bn_set(&s[1], 1);
    for (m = 1; m < N; m++) {
        p55_bn_zero(&acc);
        for (k = 1; k <= m; k++) {
            p55_bn_mul(&t, &s[k], &r[m + 1 - k]);
            p55_bn_add(&acc, &t);
        }
        p55_bn_divs(&acc, (uint32_t)m);
        r[m + 1] = acc;
        p55_bn_zero(&s[m + 1]);
        for (d = 1; d <= m + 1; d++)
            if ((m + 1) % d == 0) {
                t = r[d];
                p55_bn_muls(&t, (uint32_t)d);
                p55_bn_add(&s[m + 1], &t);
            }
    }
    acc = r[N];
    for (i = 1; 2 * i <= N; i++) {
        p55_bn_mul(&t, &r[i], &r[N - i]);
        p55_bn_sub(&acc, &t);
    }
    if (N % 2 == 0) {
        p55_bnum_t one;
        h = r[N / 2];
        p55_bn_set(&one, 1);
        t = h;
        p55_bn_add(&t, &one);
        p55_bn_mul(&t, &t, &h);
        p55_bn_divs(&t, 2);
        p55_bn_add(&acc, &t);
    }
    out = p55_bn_to_seq(&acc);
    free(r);
    free(s);
    return out;
}

static seq_t *p55_R = 0, *p55_S = 0;
static size_t p55_cap = 0, p55_have = 0;

static void p55_ensure(size_t n)
{
    size_t i, m, k, d;
    if (n + 1 > p55_cap) {
        size_t nc = p55_cap * 2;
        seq_t *R2, *S2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 64) nc = 64;
        R2 = p55_alloc_series(nc);
        S2 = p55_alloc_series(nc);
        for (i = 0; i < nc; i++) { R2[i] = 0; S2[i] = 0; }
        for (i = 0; i <= p55_have && i < p55_cap; i++) { R2[i] = p55_R[i]; S2[i] = p55_S[i]; }
        p55_R = R2;
        p55_S = S2;
        p55_cap = nc;
        if (p55_have == 0) {
            p55_R[1] = 1;
            p55_S[1] = 1;
            p55_have = 1;
        }
    }
    while (p55_have < n) {
        seq_t acc = 0, sm = 0;
        m = p55_have;
        for (k = 1; k <= m; k++)
            acc += p55_S[k] * p55_R[m + 1 - k];
        acc /= (seq_t)m;
        p55_R[m + 1] = acc;
        k = m + 1;
        for (d = 1; d * d <= k; d++)
            if (k % d == 0) {
                size_t e = k / d;
                sm += p55_R[d] * (seq_t)d;
                if (e != d) sm += p55_R[e] * (seq_t)e;
            }
        p55_S[m + 1] = sm;
        p55_have = m + 1;
    }
}

static seq_t p55_a_big(idx_t n)
{
    size_t N = (size_t)n, i;
    seq_t res;
    p55_ensure(N);
    res = p55_R[N];
    if (N % 2 == 0) {
        seq_t h = p55_R[N / 2];
        res += h * (h + 1) / 2;
    }
    for (i = 1; 2 * i <= N; i++)
        res -= p55_R[i] * p55_R[N - i];
    return res;
}

static seq_t A000055_a(idx_t n)
{
    static int w = -1;
    if (n == 0) return 1;
    if (w < 0) w = p55_width_bits();
    if (w >= 300) return p55_a_big(n);
    if (n > (idx_t)(w + 30)) return 0;
    return p55_a_fixed(n);
}

seq_t a(idx_t n)
{
    idx_t r = 0, k, i, j;
    seq_t *t, *d;
    seq_t res;

    while ((r + 1) * (r + 2) / 2 <= n) r++;
    k = n - r * (r + 1) / 2;

    t = mem_new(seq_t, (size_t)r + 1);
    d = mem_new(seq_t, (size_t)r + 1);
    for (i = 0; i <= r; i++) t[i] = A000055_a(i);

    d[0] = 1;
    for (i = 1; i <= k; i++) {
        seq_t s = 0;
        for (j = 0; j < i; j++)
            s += t[i - 1 - j] * d[j];
        d[i] = s;
    }
    res = t[r - k] * d[k];
    mem_free(t);
    mem_free(d);
    return res;
}
