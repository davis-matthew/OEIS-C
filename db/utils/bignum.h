/* bignum: small unsigned multi-precision integers (32-bit limbs) for the
 * fixed-width builds, where an exact intermediate may exceed 128 bits while
 * the term itself still fits.  bn_to_seq folds a value into seq_t (exact in
 * the big build, mod 2^w otherwise).
 * Shared helper of the OEIS-C database (db/utils). */
#ifndef OEISC_UTILS_BIGNUM_H
#define OEISC_UTILS_BIGNUM_H
#include <stdint.h>
#include <stdlib.h>

/* value = sum d[i] * 2^(32 i), i < n; n == 0 is zero; d[n-1] != 0 */
typedef struct { uint32_t *d; int n, cap; } bn;

static void bn_reserve(bn *x, int c)
{
    if (c <= x->cap) return;
    int nc = x->cap ? x->cap : 4;
    while (nc < c) nc *= 2;
    x->d = (uint32_t *)realloc(x->d, (size_t)nc * sizeof(uint32_t));
    x->cap = nc;
}
static void bn_free(bn *x) { free(x->d); x->d = NULL; x->n = x->cap = 0; }
static void bn_trim(bn *x) { while (x->n && !x->d[x->n - 1]) x->n--; }
static void bn_set_u64(bn *x, uint64_t v)
{
    bn_reserve(x, 2);
    x->n = 0;
    while (v) { x->d[x->n++] = (uint32_t)v; v >>= 32; }
}
static void bn_set_u128(bn *x, unsigned __int128 v)
{
    bn_reserve(x, 4);
    x->n = 0;
    while (v) { x->d[x->n++] = (uint32_t)v; v >>= 32; }
}
static void bn_copy(bn *x, const bn *y)
{
    if (x == y) return;
    bn_reserve(x, y->n);
    for (int i = 0; i < y->n; i++) x->d[i] = y->d[i];
    x->n = y->n;
}
static int bn_is_zero(const bn *x) { return x->n == 0; }
static int bn_is_odd(const bn *x) { return x->n && (x->d[0] & 1); }
static int bn_cmp(const bn *x, const bn *y)
{
    if (x->n != y->n) return x->n < y->n ? -1 : 1;
    for (int i = x->n - 1; i >= 0; i--)
        if (x->d[i] != y->d[i]) return x->d[i] < y->d[i] ? -1 : 1;
    return 0;
}
static int bn_cmp_u64(const bn *x, uint64_t v)
{
    if (x->n > 2) return 1;
    uint64_t w = x->n == 0 ? 0 : x->n == 1 ? x->d[0] : ((uint64_t)x->d[1] << 32 | x->d[0]);
    return w < v ? -1 : w > v;
}
/* whether x < 2^64, and its value */
static int bn_fits_u64(const bn *x) { return x->n <= 2; }
static uint64_t bn_low_u64(const bn *x)
{
    return x->n == 0 ? 0 : x->n == 1 ? x->d[0] : ((uint64_t)x->d[1] << 32 | x->d[0]);
}
static unsigned __int128 bn_low_u128(const bn *x)
{
    unsigned __int128 v = 0;
    for (int i = (x->n < 4 ? x->n : 4) - 1; i >= 0; i--) v = (v << 32) | x->d[i];
    return v;
}
static int bn_bits(const bn *x)
{
    if (!x->n) return 0;
    int b = 32 * (x->n - 1);
    for (uint32_t t = x->d[x->n - 1]; t; t >>= 1) b++;
    return b;
}
/* x = y + z (any aliasing) */
static void bn_add(bn *x, const bn *y, const bn *z)
{
    int n = y->n > z->n ? y->n : z->n;
    bn_reserve(x, n + 1);
    uint64_t c = 0;
    for (int i = 0; i < n; i++) {
        c += (uint64_t)(i < y->n ? y->d[i] : 0) + (i < z->n ? z->d[i] : 0);
        x->d[i] = (uint32_t)c; c >>= 32;
    }
    x->n = n;
    if (c) x->d[x->n++] = (uint32_t)c;
}
/* x = y - z, requires y >= z (any aliasing) */
static void bn_sub(bn *x, const bn *y, const bn *z)
{
    bn_reserve(x, y->n);
    int64_t b = 0;
    for (int i = 0; i < y->n; i++) {
        int64_t t = (int64_t)y->d[i] - (i < z->n ? (int64_t)z->d[i] : 0) - b;
        b = t < 0;
        x->d[i] = (uint32_t)(t + (b ? ((int64_t)1 << 32) : 0));
    }
    x->n = y->n;
    bn_trim(x);
}
static void bn_add_u64(bn *x, uint64_t v)
{
    bn t = {0};
    bn_set_u64(&t, v);
    bn_add(x, x, &t);
    bn_free(&t);
}
/* x -= v, requires x >= v */
static void bn_sub_u64(bn *x, uint64_t v)
{
    bn t = {0};
    bn_set_u64(&t, v);
    bn_sub(x, x, &t);
    bn_free(&t);
}
static void bn_mul_u32(bn *x, uint32_t m)
{
    if (m == 0) { x->n = 0; return; }
    uint64_t c = 0;
    for (int i = 0; i < x->n; i++) { c += (uint64_t)x->d[i] * m; x->d[i] = (uint32_t)c; c >>= 32; }
    if (c) { bn_reserve(x, x->n + 1); x->d[x->n++] = (uint32_t)c; }
}
/* x = y * z (any aliasing) */
static void bn_mul(bn *x, const bn *y, const bn *z)
{
    if (!y->n || !z->n) { x->n = 0; return; }
    int n = y->n + z->n;
    uint32_t *r = (uint32_t *)calloc((size_t)n, sizeof(uint32_t));
    for (int i = 0; i < y->n; i++) {
        uint64_t c = 0;
        for (int j = 0; j < z->n; j++) {
            c += (uint64_t)r[i + j] + (uint64_t)y->d[i] * z->d[j];
            r[i + j] = (uint32_t)c; c >>= 32;
        }
        r[i + z->n] = (uint32_t)c;
    }
    free(x->d);
    x->d = r; x->cap = n; x->n = n;
    bn_trim(x);
}
static void bn_mul_u64(bn *x, uint64_t v)
{
    bn t = {0};
    bn_set_u64(&t, v);
    bn_mul(x, x, &t);
    bn_free(&t);
}
/* x /= m, returns the remainder */
static uint32_t bn_divmod_u32(bn *x, uint32_t m)
{
    uint64_t r = 0;
    for (int i = x->n - 1; i >= 0; i--) { r = (r << 32) | x->d[i]; x->d[i] = (uint32_t)(r / m); r %= m; }
    bn_trim(x);
    return (uint32_t)r;
}
static uint32_t bn_mod_u32(const bn *x, uint32_t m)
{
    uint64_t r = 0;
    for (int i = x->n - 1; i >= 0; i--) r = ((r << 32) | x->d[i]) % m;
    return (uint32_t)r;
}
static void bn_shl(bn *x, int k)       /* x <<= k */
{
    if (!x->n || !k) return;
    int w = k / 32, s = k % 32;
    bn_reserve(x, x->n + w + 1);
    x->d[x->n + w] = 0;
    for (int i = x->n - 1; i >= 0; i--) {
        uint32_t v = x->d[i];
        x->d[i + w + 1] |= s ? v >> (32 - s) : 0;
        x->d[i + w] = v << s;
    }
    for (int i = 0; i < w; i++) x->d[i] = 0;
    x->n += w + 1;
    bn_trim(x);
}
static void bn_shr(bn *x, int k)       /* x >>= k */
{
    int w = k / 32, s = k % 32;
    if (w >= x->n) { x->n = 0; return; }
    for (int i = 0; i < x->n - w; i++) {
        uint32_t lo = x->d[i + w] >> s, hi = (s && i + w + 1 < x->n) ? x->d[i + w + 1] << (32 - s) : 0;
        x->d[i] = lo | hi;
    }
    x->n -= w;
    bn_trim(x);
}
static int bn_ctz(const bn *x)          /* trailing zero bits, x != 0 */
{
    int i = 0;
    while (!x->d[i]) i++;
    return 32 * i + __builtin_ctz(x->d[i]);
}
/* q = y / z, r = y % z (z != 0); q or r may be NULL; no aliasing of q, r with y, z */
static void bn_divmod(bn *q, bn *r, const bn *y, const bn *z)
{
    bn rem = {0}, quo = {0}, t = {0};
    if (z->n == 1) {
        bn_copy(&quo, y);
        uint32_t m = bn_divmod_u32(&quo, z->d[0]);
        bn_set_u64(&rem, m);
    } else if (bn_cmp(y, z) < 0) {
        bn_copy(&rem, y);
    } else {                           /* binary long division */
        int nb = bn_bits(y);
        bn_reserve(&quo, y->n);
        for (int i = 0; i < y->n; i++) quo.d[i] = 0;
        quo.n = y->n;
        for (int b = nb - 1; b >= 0; b--) {
            bn_shl(&rem, 1);
            if ((y->d[b / 32] >> (b % 32)) & 1) {
                if (!rem.n) { bn_reserve(&rem, 1); rem.d[0] = 0; rem.n = 1; }
                rem.d[0] |= 1;
            }
            if (bn_cmp(&rem, z) >= 0) { bn_sub(&rem, &rem, z); quo.d[b / 32] |= (uint32_t)1 << (b % 32); }
        }
        bn_trim(&quo);
    }
    if (q) { bn_copy(q, &quo); }
    if (r) { bn_copy(r, &rem); }
    bn_free(&rem); bn_free(&quo); bn_free(&t);
}
/* x = gcd(y, z) (binary gcd) */
static void bn_gcd(bn *x, const bn *y, const bn *z)
{
    bn u = {0}, v = {0};
    bn_copy(&u, y); bn_copy(&v, z);
    if (!u.n) { bn_copy(x, &v); bn_free(&u); bn_free(&v); return; }
    if (!v.n) { bn_copy(x, &u); bn_free(&u); bn_free(&v); return; }
    int su = bn_ctz(&u), sv = bn_ctz(&v), k = su < sv ? su : sv;
    bn_shr(&u, su); bn_shr(&v, sv);
    while (v.n) {
        bn_shr(&v, bn_ctz(&v));
        if (bn_cmp(&u, &v) > 0) { bn t = u; u = v; v = t; }
        bn_sub(&v, &v, &u);
    }
    bn_shl(&u, k);
    bn_copy(x, &u);
    bn_free(&u); bn_free(&v);
}
/* x = b^e */
static void bn_pow_u64(bn *x, uint64_t b, uint64_t e)
{
    bn r = {0}, s = {0};
    bn_set_u64(&r, 1); bn_set_u64(&s, b);
    while (e) {
        if (e & 1) bn_mul(&r, &r, &s);
        e >>= 1;
        if (e) bn_mul(&s, &s, &s);
    }
    bn_copy(x, &r);
    bn_free(&r); bn_free(&s);
}
/* decimal digits, least significant first, into a malloc'd array; returns count (>= 1) */
static int bn_decimal(const bn *x, unsigned char **out)
{
    bn t = {0};
    bn_copy(&t, x);
    int cap = 10 * (x->n + 1) + 1, k = 0;
    unsigned char *d = (unsigned char *)malloc((size_t)cap);
    do {
        uint32_t r = bn_divmod_u32(&t, 1000000000u);
        for (int i = 0; i < 9; i++) { d[k++] = (unsigned char)(r % 10); r /= 10; }
    } while (t.n);
    while (k > 1 && d[k - 1] == 0) k--;
    bn_free(&t);
    *out = d;
    return k;
}
static seq_t bn_to_seq(const bn *x)
{
#ifdef __cplusplus
    seq_t v = 0;
    for (int i = x->n - 1; i >= 0; i--) v = (v << 32) + (seq_t)x->d[i];
    return v;
#else
    return (seq_t)bn_low_u128(x);
#endif
}

#endif
