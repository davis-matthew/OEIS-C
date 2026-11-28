/*
 * A098691  Array T(q,n) by antidiagonals: number of self-reciprocal
 *          polynomials of degree 2*n over GF(q) (for q >= 2 and n >= 1).
 * https://oeis.org/A098691
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(q,m) = (1/(2m)) Sum_{d | m, d odd} mu(d) (q^(m/d) - (q mod 2)),
 *            read by antidiagonals q + m = 3, 4, ...; exact multi-limb arithmetic
 * Range:     u8 n <= 33, u16 n <= 74, u32 n <= 182, u64 n <= 427,
 *            u128 n <= 1161, big any n
 * Validated: full, pass, 1275 terms through n = 1276 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* minimal unsigned bignum: little-endian 32-bit limbs, growable */
typedef struct { uint32_t *d; int n, cap; } bn;

static void bn_reserve(bn *x, int c)
{
    if (c <= x->cap) return;
    int nc = x->cap ? x->cap : 8;
    while (nc < c) nc *= 2;
    x->d = (uint32_t *)realloc(x->d, (size_t)nc * sizeof(uint32_t));
    x->cap = nc;
}
static void bn_free(bn *x) { free(x->d); x->d = NULL; x->n = x->cap = 0; }
static void bn_set(bn *x, uint64_t v)
{
    bn_reserve(x, 2);
    x->n = 0;
    while (v) { x->d[x->n++] = (uint32_t)v; v >>= 32; }
}
static void bn_copy(bn *x, const bn *y)
{
    bn_reserve(x, y->n);
    for (int i = 0; i < y->n; i++) x->d[i] = y->d[i];
    x->n = y->n;
}
static void bn_mulsmall(bn *x, uint32_t m)
{
    uint64_t c = 0;
    if (m == 0) { x->n = 0; return; }
    for (int i = 0; i < x->n; i++) { c += (uint64_t)x->d[i] * m; x->d[i] = (uint32_t)c; c >>= 32; }
    if (c) { bn_reserve(x, x->n + 1); x->d[x->n++] = (uint32_t)c; }
}
static void bn_add(bn *x, const bn *y)
{
    uint64_t c = 0;
    int n = x->n > y->n ? x->n : y->n;
    bn_reserve(x, n + 1);
    for (int i = 0; i < n; i++) {
        c += (uint64_t)(i < x->n ? x->d[i] : 0) + (i < y->n ? y->d[i] : 0);
        x->d[i] = (uint32_t)c; c >>= 32;
    }
    x->n = n;
    if (c) x->d[x->n++] = (uint32_t)c;
}
static void bn_sub(bn *x, const bn *y)   /* x -= y, requires x >= y */
{
    int64_t b = 0;
    for (int i = 0; i < x->n; i++) {
        int64_t t = (int64_t)x->d[i] - (i < y->n ? (int64_t)y->d[i] : 0) - b;
        b = t < 0;
        if (t < 0) t += (int64_t)1 << 32;
        x->d[i] = (uint32_t)t;
    }
    while (x->n && !x->d[x->n - 1]) x->n--;
}
static uint32_t bn_divsmall(bn *x, uint32_t m)  /* x /= m, returns remainder */
{
    uint64_t r = 0;
    for (int i = x->n - 1; i >= 0; i--) { r = (r << 32) | x->d[i]; x->d[i] = (uint32_t)(r / m); r %= m; }
    while (x->n && !x->d[x->n - 1]) x->n--;
    return (uint32_t)r;
}
static seq_t bn_to_seq(const bn *x)   /* exact in the big build, mod 2^w otherwise */
{
#ifdef __cplusplus
    seq_t v = 0;
    for (int i = x->n - 1; i >= 0; i--) v = (v << 32) + (seq_t)x->d[i];
    return v;
#else
    unsigned __int128 v = 0;
    for (int i = x->n - 1; i >= 0; i--) v = (v << 32) | x->d[i];
    return (seq_t)v;
#endif
}

static int mobius_odd(uint64_t d)
{
    int mu = 1;
    for (uint64_t p = 3; p * p <= d; p += 2)
        if (d % p == 0) {
            d /= p;
            if (d % p == 0) return 0;
            mu = -mu;
        }
    return d > 1 ? -mu : mu;
}

seq_t a(idx_t n)
{
    uint64_t z = (uint64_t)n - 2, S = 3;
    while ((S - 2) * (S - 1) / 2 <= z) S++;
    uint64_t m = z - (S - 3) * (S - 2) / 2 + 1, q = S - m;
    bn pos = {0}, neg = {0}, t = {0};
    bn_set(&pos, 0); bn_set(&neg, 0);
    for (uint64_t d = 1; d <= m; d += 2) {
        if (m % d) continue;
        int mu = mobius_odd(d);
        if (!mu) continue;
        bn_set(&t, 1);
        for (uint64_t i = 0; i < m / d; i++) bn_mulsmall(&t, (uint32_t)q);
        if (mu > 0) bn_add(&pos, &t); else bn_add(&neg, &t);
        if (q & 1) { bn_set(&t, 1); if (mu > 0) bn_add(&neg, &t); else bn_add(&pos, &t); }
    }
    bn_sub(&pos, &neg);
    bn_divsmall(&pos, (uint32_t)(2 * m));
    seq_t r = bn_to_seq(&pos);
    bn_free(&pos); bn_free(&neg); bn_free(&t);
    return r;
}
