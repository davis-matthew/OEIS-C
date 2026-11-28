/*
 * A144802  Decimal expansion of the constant 1.880678543683078094492191765...
 *          arising in A082732.
 * https://oeis.org/A144802
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  cons, nonn
 * Formula:   c = lim_{k->oo} (A082732(k) - 1/2)^(1/2^(k-2)), A082732(1)=1,
 *            A082732(2)=3, A082732(3)=4,
 *            A082732(k)=A082732(k-1)^2-A082732(k-1)+1; a(n) is the n-th
 *            decimal digit of c (a(1)=1). Computed with a private bignum:
 *            exact A082732(k), then repeated Newton square roots
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t *d; size_t n; } C144802_Big;

static C144802_Big c144802_alloc(size_t n)
{
    C144802_Big r;
    r.d = (uint32_t *)calloc(n ? n : 1, sizeof(uint32_t));
    r.n = n;
    return r;
}
static void c144802_norm(C144802_Big *a) { while (a->n && !a->d[a->n - 1]) a->n--; }
static void c144802_free(C144802_Big *a) { free(a->d); a->d = 0; a->n = 0; }
static C144802_Big c144802_small(uint32_t v)
{
    C144802_Big r = c144802_alloc(1);
    r.d[0] = v;
    c144802_norm(&r);
    return r;
}
static size_t c144802_bits(C144802_Big a)
{
    if (!a.n) return 0;
    uint32_t t = a.d[a.n - 1];
    size_t b = 0;
    while (t) { b++; t >>= 1; }
    return (a.n - 1) * 32 + b;
}
static int c144802_cmp(C144802_Big a, C144802_Big b)
{
    if (a.n != b.n) return a.n < b.n ? -1 : 1;
    for (size_t i = a.n; i-- > 0;) {
        if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
    }
    return 0;
}
static C144802_Big c144802_shl(C144802_Big a, size_t s)
{
    size_t ls = s / 32, bs = s % 32;
    C144802_Big r = c144802_alloc(a.n + ls + 1);
    for (size_t i = 0; i < a.n; i++) {
        r.d[i + ls] |= a.d[i] << bs;
        if (bs) r.d[i + ls + 1] |= a.d[i] >> (32 - bs);
    }
    c144802_norm(&r);
    return r;
}
static C144802_Big c144802_shr(C144802_Big a, size_t s)
{
    size_t ls = s / 32, bs = s % 32;
    if (ls >= a.n) return c144802_alloc(0);
    C144802_Big r = c144802_alloc(a.n - ls);
    for (size_t i = ls; i < a.n; i++) {
        uint32_t v = a.d[i] >> bs;
        if (bs && i + 1 < a.n) v |= a.d[i + 1] << (32 - bs);
        r.d[i - ls] = v;
    }
    c144802_norm(&r);
    return r;
}
static C144802_Big c144802_add(C144802_Big a, C144802_Big b)
{
    size_t n = a.n > b.n ? a.n : b.n;
    C144802_Big r = c144802_alloc(n + 1);
    uint64_t c = 0;
    for (size_t i = 0; i < n; i++) {
        uint64_t t = c;
        if (i < a.n) t += a.d[i];
        if (i < b.n) t += b.d[i];
        r.d[i] = (uint32_t)t;
        c = t >> 32;
    }
    r.d[n] = (uint32_t)c;
    c144802_norm(&r);
    return r;
}
/* requires a >= b */
static C144802_Big c144802_sub(C144802_Big a, C144802_Big b)
{
    C144802_Big r = c144802_alloc(a.n);
    int64_t br = 0;
    for (size_t i = 0; i < a.n; i++) {
        int64_t t = (int64_t)a.d[i] - br - (i < b.n ? (int64_t)b.d[i] : 0);
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        r.d[i] = (uint32_t)t;
    }
    c144802_norm(&r);
    return r;
}
static C144802_Big c144802_mul(C144802_Big a, C144802_Big b)
{
    if (!a.n || !b.n) return c144802_alloc(0);
    C144802_Big r = c144802_alloc(a.n + b.n);
    for (size_t i = 0; i < a.n; i++) {
        uint64_t c = 0;
        uint64_t ai = a.d[i];
        for (size_t j = 0; j < b.n; j++) {
            uint64_t t = ai * b.d[j] + r.d[i + j] + c;
            r.d[i + j] = (uint32_t)t;
            c = t >> 32;
        }
        r.d[i + b.n] = (uint32_t)c;
    }
    c144802_norm(&r);
    return r;
}
/* quotient of u / v, v > 0 (Knuth algorithm D) */
static C144802_Big c144802_div(C144802_Big u, C144802_Big v)
{
    if (c144802_cmp(u, v) < 0) return c144802_alloc(0);
    size_t n = v.n;
    if (n == 1) {
        C144802_Big q = c144802_alloc(u.n);
        uint64_t rem = 0;
        for (size_t i = u.n; i-- > 0;) {
            uint64_t cur = (rem << 32) | u.d[i];
            q.d[i] = (uint32_t)(cur / v.d[0]);
            rem = cur % v.d[0];
        }
        c144802_norm(&q);
        return q;
    }
    size_t m = u.n - n;
    unsigned s = 0;
    { uint32_t t = v.d[n - 1]; while (!(t & 0x80000000u)) { t <<= 1; s++; } }
    uint32_t *vn = (uint32_t *)calloc(n, sizeof(uint32_t));
    uint32_t *un = (uint32_t *)calloc(u.n + 1, sizeof(uint32_t));
    for (size_t i = n; i-- > 1;)
        vn[i] = (v.d[i] << s) | (s ? (v.d[i - 1] >> (32 - s)) : 0);
    vn[0] = v.d[0] << s;
    un[u.n] = s ? (u.d[u.n - 1] >> (32 - s)) : 0;
    for (size_t i = u.n; i-- > 1;)
        un[i] = (u.d[i] << s) | (s ? (u.d[i - 1] >> (32 - s)) : 0);
    un[0] = u.d[0] << s;
    C144802_Big q = c144802_alloc(m + 1);
    const uint64_t B = (uint64_t)1 << 32;
    for (size_t jj = m + 1; jj-- > 0;) {
        size_t j = jj;
        uint64_t num = ((uint64_t)un[j + n] << 32) | un[j + n - 1];
        uint64_t qhat = num / vn[n - 1];
        uint64_t rhat = num % vn[n - 1];
        while (qhat >= B || qhat * vn[n - 2] > ((rhat << 32) | un[j + n - 2])) {
            qhat--;
            rhat += vn[n - 1];
            if (rhat >= B) break;
        }
        int64_t k = 0, t;
        for (size_t i = 0; i < n; i++) {
            uint64_t p = qhat * vn[i];
            t = (int64_t)un[i + j] - k - (int64_t)(p & 0xFFFFFFFFu);
            un[i + j] = (uint32_t)t;
            k = (int64_t)(p >> 32) - (t >> 32);
        }
        t = (int64_t)un[j + n] - k;
        un[j + n] = (uint32_t)t;
        q.d[j] = (uint32_t)qhat;
        if (t < 0) {
            q.d[j]--;
            uint64_t c = 0;
            for (size_t i = 0; i < n; i++) {
                uint64_t tt = (uint64_t)un[i + j] + vn[i] + c;
                un[i + j] = (uint32_t)tt;
                c = tt >> 32;
            }
            un[j + n] += (uint32_t)c;
        }
    }
    free(vn);
    free(un);
    c144802_norm(&q);
    return q;
}
static C144802_Big c144802_isqrt(C144802_Big N)
{
    C144802_Big one = c144802_small(1);
    C144802_Big x = c144802_shl(one, (c144802_bits(N) + 1) / 2);
    c144802_free(&one);
    for (;;) {
        C144802_Big q = c144802_div(N, x);
        C144802_Big s = c144802_add(x, q);
        C144802_Big y = c144802_shr(s, 1);
        c144802_free(&q);
        c144802_free(&s);
        if (c144802_cmp(y, x) >= 0) { c144802_free(&y); break; }
        c144802_free(&x);
        x = y;
    }
    return x;
}

static unsigned char *c144802_dig = 0;
static idx_t c144802_cnt = 0;

static void c144802_compute(size_t cap)
{
    size_t F = cap * 3322 / 1000 + 100;
    size_t P = F / 32 + 3;
    size_t target = F / 2 + 40;
    /* exact A082732(k) */
    C144802_Big a = c144802_small(4);
    C144802_Big one = c144802_small(1);
    size_t k = 3;
    while (c144802_bits(a) < target) {
        C144802_Big s = c144802_mul(a, a);
        C144802_Big t = c144802_sub(s, a);
        C144802_Big u = c144802_add(t, one);
        c144802_free(&s); c144802_free(&t); c144802_free(&a);
        a = u;
        k++;
    }
    /* value 2*b = 2a - 1, so b = M * 2^e with M = 2a-1, e = -1 */
    C144802_Big a2 = c144802_shl(a, 1);
    C144802_Big M = c144802_sub(a2, one);
    c144802_free(&a2); c144802_free(&a); c144802_free(&one);
    long long e = -1;
    for (size_t step = 0; step + 2 < k; step++) {
        if (M.n > 2 * P) {
            size_t drop = M.n - 2 * P;
            C144802_Big t = c144802_shr(M, 32 * drop);
            c144802_free(&M);
            M = t;
            e += (long long)(32 * drop);
        }
        if (e & 1) {
            C144802_Big t = c144802_shl(M, 1);
            c144802_free(&M);
            M = t;
            e--;
        }
        size_t bits = c144802_bits(M);
        size_t want = 64 * P;
        size_t tt = bits < want ? (want - bits) / 2 : 0;
        if (tt) {
            C144802_Big t = c144802_shl(M, 2 * tt);
            c144802_free(&M);
            M = t;
            e -= (long long)(2 * tt);
        }
        C144802_Big R = c144802_isqrt(M);
        c144802_free(&M);
        M = R;
        e /= 2;
    }
    size_t f = (size_t)(-e);
    size_t sh = (32 - f % 32) % 32;
    if (sh) {
        C144802_Big t = c144802_shl(M, sh);
        c144802_free(&M);
        M = t;
        f += sh;
    }
    size_t W = f / 32;
    uint32_t *fr = (uint32_t *)calloc(W + 1, sizeof(uint32_t));
    for (size_t i = 0; i < M.n && i < W + 1; i++) fr[i] = M.d[i];
    fr[W] = 0;
    c144802_free(&M);

    unsigned char *dg = (unsigned char *)malloc(cap + 16);
    dg[0] = 1;
    size_t pos = 1;
    while (pos < cap) {
        uint64_t carry = 0;
        for (size_t i = 0; i < W; i++) {
            uint64_t p = (uint64_t)fr[i] * 1000000000u + carry;
            fr[i] = (uint32_t)p;
            carry = p >> 32;
        }
        uint32_t chunk = (uint32_t)carry;
        for (int d = 8; d >= 0; d--) {
            dg[pos + (size_t)d] = (unsigned char)(chunk % 10);
            chunk /= 10;
        }
        pos += 9;
    }
    free(fr);
    free(c144802_dig);
    c144802_dig = dg;
    c144802_cnt = (idx_t)cap;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > c144802_cnt) {
        size_t cap = (size_t)n;
        if (cap < 2 * (size_t)c144802_cnt) cap = 2 * (size_t)c144802_cnt;
        if (cap < 128) cap = 128;
        c144802_compute(cap);
    }
    return (seq_t)c144802_dig[n - 1];
}
