/*
 * A200581  a(n) = gcd(t(n), t(2*n)), where t = A200218.
 * https://oeis.org/A200581
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(|t(n)|, |t(2n)|), where |t(m)| = b(m) satisfies b(m)
 *            = 1860497*(b(m-1) + b(m-2)) - b(m-3), b(1) = 297, b(2) =
 *            548147655, b(3) = 1019827620252441 (t = A200218, t(m) = (-1)^m
 *            b(m)). The terms are computed exactly in an internal multi-limb
 *            integer, and a binary gcd is applied. Only the gc...
 * Range:     u8 none, u16 n <= 1, u32 n <= 3, u64 n <= 6, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int A200581_iszero(const uint32_t *x, size_t L)
{
    size_t i;
    for (i = 0; i < L; ++i)
        if (x[i]) return 0;
    return 1;
}

static size_t A200581_ctz(const uint32_t *x, size_t L)
{
    size_t i = 0, k = 0;
    uint32_t w;
    while (i < L && x[i] == 0) ++i;
    if (i == L) return 0;
    w = x[i];
    while (!(w & 1u)) { w >>= 1; ++k; }
    return i * 32 + k;
}

static void A200581_shr(uint32_t *x, size_t L, size_t s)
{
    size_t w = s / 32, b = s % 32, i;
    if (s == 0) return;
    for (i = 0; i < L; ++i) {
        uint32_t lo = (i + w < L) ? x[i + w] : 0;
        uint32_t hi = (i + w + 1 < L) ? x[i + w + 1] : 0;
        x[i] = b ? (uint32_t)((lo >> b) | (hi << (32 - b))) : lo;
    }
}

static void A200581_shl(uint32_t *x, size_t L, size_t s)
{
    size_t w = s / 32, b = s % 32, i;
    if (s == 0) return;
    for (i = L; i-- > 0;) {
        if (i >= w) {
            uint32_t lo = x[i - w];
            uint32_t lo2 = (i >= w + 1) ? x[i - w - 1] : 0;
            x[i] = b ? (uint32_t)((lo << b) | (lo2 >> (32 - b))) : lo;
        } else {
            x[i] = 0;
        }
    }
}

static int A200581_cmp(const uint32_t *x, const uint32_t *y, size_t L)
{
    size_t i;
    for (i = L; i-- > 0;) {
        if (x[i] != y[i]) return x[i] > y[i] ? 1 : -1;
    }
    return 0;
}

/* x -= y, requires x >= y */
static void A200581_sub(uint32_t *x, const uint32_t *y, size_t L)
{
    uint64_t borrow = 0;
    size_t i;
    for (i = 0; i < L; ++i) {
        uint64_t d = (uint64_t)x[i] - (uint64_t)y[i] - borrow;
        x[i] = (uint32_t)d;
        borrow = (d >> 63) & 1u;
    }
}

static void A200581_set(uint32_t *x, size_t L, uint64_t v)
{
    memset(x, 0, L * sizeof(uint32_t));
    x[0] = (uint32_t)v;
    if (L > 1) x[1] = (uint32_t)(v >> 32);
}

/* out = c*(p3 + p2) - p1 */
static void A200581_step(uint32_t *out, const uint32_t *p1, const uint32_t *p2,
                         const uint32_t *p3, size_t L)
{
    const uint64_t c = 1860497u;
    uint64_t carry = 0, mcarry = 0;
    size_t i;
    for (i = 0; i < L; ++i) {
        uint64_t s = (uint64_t)p3[i] + (uint64_t)p2[i] + carry;
        uint64_t prod;
        carry = s >> 32;
        prod = (s & 0xffffffffu) * c + mcarry;
        out[i] = (uint32_t)prod;
        mcarry = prod >> 32;
    }
    A200581_sub(out, p1, L);
}

seq_t a(idx_t n)
{
    size_t L, i;
    idx_t m, target2;
    uint32_t *buf, *t1, *t2, *t3, *t4, *bn, *b2n, *u, *v;
    size_t k, ku, kv;
    seq_t r = 0;

    if (n < 1) return 0;
    target2 = 2 * n;
    L = (size_t)((target2 * 21 + 64) / 32 + 4);

    buf = (uint32_t *)calloc(6 * L, sizeof(uint32_t));
    if (!buf) abort();
    t1 = buf; t2 = buf + L; t3 = buf + 2 * L; t4 = buf + 3 * L;
    bn = buf + 4 * L; b2n = buf + 5 * L;

    A200581_set(t1, L, 297u);
    A200581_set(t2, L, 548147655u);
    A200581_set(t3, L, 1019827620252441ULL);

    for (m = 1; m <= target2; ++m) {
        const uint32_t *term;
        if (m == 1) term = t1;
        else if (m == 2) term = t2;
        else if (m == 3) term = t3;
        else {
            uint32_t *tmp;
            A200581_step(t4, t1, t2, t3, L);
            tmp = t1; t1 = t2; t2 = t3; t3 = t4; t4 = tmp;
            term = t3;
        }
        if (m == n) memcpy(bn, term, L * sizeof(uint32_t));
        if (m == target2) memcpy(b2n, term, L * sizeof(uint32_t));
    }

    /* binary gcd */
    u = bn; v = b2n;
    if (A200581_iszero(u, L)) { u = b2n; k = 0; }
    else if (A200581_iszero(v, L)) { k = 0; }
    else {
        ku = A200581_ctz(u, L);
        kv = A200581_ctz(v, L);
        k = ku < kv ? ku : kv;
        A200581_shr(u, L, ku);
        do {
            A200581_shr(v, L, A200581_ctz(v, L));
            if (A200581_cmp(u, v, L) > 0) { uint32_t *tmp = u; u = v; v = tmp; }
            A200581_sub(v, u, L);
        } while (!A200581_iszero(v, L));
        A200581_shl(u, L, k);
    }

    for (i = L; i-- > 0;) {
        r = r * (seq_t)65536;
        r = r * (seq_t)65536;
        r += (seq_t)u[i];
    }

    free(buf);
    return r;
}
