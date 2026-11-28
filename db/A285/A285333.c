/*
 * A285333  a(n) = A048675(A285332(n)).
 * https://oeis.org/A285333
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = A048675(A285332(n)), where A285332(0) = 1, A285332(1) =
 *            2, A285332(2n) = A019565(A285332(n)), A285332(2n+1) =
 *            A065642(A285332(n)). Intermediates are held as exact
 *            prime-exponent vectors plus an internal bignum (so nothing
 *            overflows); A065642 is found by searching for the next smooth
 *            cofactor
 * Range:     u8 n <= 43, u16 n <= 87, u32 n <= 175, u64 n <= 255,
 *            u128 n <= 351, big any n
 * Validated: full, pass, 1024 terms through n = 1023 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>

static uint32_t *s333_pl = NULL;
static size_t s333_pc = 0;
static size_t s333_lim = 0;

static void s333_ensure(size_t k)
{
    while (s333_pc <= k) {
        size_t lim = s333_lim ? s333_lim * 2 : 4096;
        unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
        size_t cnt = 0, i, j;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
            }
        }
        free(s333_pl);
        s333_pl = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
        cnt = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) s333_pl[cnt++] = (uint32_t)i;
        free(comp);
        s333_pc = cnt;
        s333_lim = lim;
    }
}

/* ---- minimal unsigned bignum (32-bit limbs, little endian) ---- */
typedef struct { uint32_t *d; size_t n, cap; } s333_bn;

static void s333_bn_init(s333_bn *x)
{
    x->cap = 8; x->n = 1;
    x->d = (uint32_t *)malloc(x->cap * sizeof(uint32_t));
    x->d[0] = 1;
}
static void s333_bn_free(s333_bn *x) { free(x->d); x->d = NULL; x->n = x->cap = 0; }
static void s333_bn_grow(s333_bn *x)
{
    if (x->n == x->cap) {
        x->cap *= 2;
        x->d = (uint32_t *)realloc(x->d, x->cap * sizeof(uint32_t));
    }
}
static void s333_bn_copy(s333_bn *dst, const s333_bn *src)
{
    if (dst->cap < src->n) {
        dst->cap = src->n;
        dst->d = (uint32_t *)realloc(dst->d, dst->cap * sizeof(uint32_t));
    }
    memcpy(dst->d, src->d, src->n * sizeof(uint32_t));
    dst->n = src->n;
}
static void s333_bn_mul_small(s333_bn *x, uint32_t m)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < x->n; i++) {
        uint64_t t = (uint64_t)x->d[i] * m + carry;
        x->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) { s333_bn_grow(x); x->d[x->n++] = (uint32_t)carry; }
}
static void s333_bn_add1(s333_bn *x)
{
    for (size_t i = 0; i < x->n; i++) {
        if (++x->d[i] != 0) return;
    }
    s333_bn_grow(x);
    x->d[x->n++] = 1;
}
static uint32_t s333_bn_mod_small(const s333_bn *x, uint32_t p)
{
    uint64_t r = 0;
    for (size_t i = x->n; i-- > 0;)
        r = ((r << 32) | x->d[i]) % p;
    return (uint32_t)r;
}
static void s333_bn_div_small(s333_bn *x, uint32_t p)
{
    uint64_t r = 0;
    for (size_t i = x->n; i-- > 0;) {
        uint64_t cur = (r << 32) | x->d[i];
        x->d[i] = (uint32_t)(cur / p);
        r = cur % p;
    }
    while (x->n > 1 && x->d[x->n - 1] == 0) x->n--;
}
static bool s333_bn_is_one(const s333_bn *x) { return x->n == 1 && x->d[0] == 1; }

/* ---- exponent vectors ---- */
typedef struct { uint32_t *e; size_t len; } s333_vec;

static void s333_from_vec(s333_bn *out, const uint32_t *e, size_t len)
{
    out->n = 1; out->d[0] = 1;
    s333_ensure(len);
    uint64_t acc = 1;
    for (size_t i = 0; i < len; i++) {
        uint32_t p = s333_pl[i];
        for (uint32_t j = 0; j < e[i]; j++) {
            if (acc * p > 0xFFFFFFFFull) { s333_bn_mul_small(out, (uint32_t)acc); acc = 1; }
            acc *= p;
        }
    }
    if (acc > 1) s333_bn_mul_small(out, (uint32_t)acc);
}

/* A019565 on the represented value */
static void s333_A019565(s333_vec *v)
{
    s333_bn x; s333_bn_init(&x);
    s333_from_vec(&x, v->e, v->len);
    size_t bits = x.n * 32;
    free(v->e);
    v->e = (uint32_t *)calloc(bits + 1, sizeof(uint32_t));
    v->len = 0;
    for (size_t i = 0; i < bits; i++) {
        if ((x.d[i >> 5] >> (i & 31)) & 1u) { v->e[i] = 1; v->len = i + 1; }
    }
    s333_bn_free(&x);
}

/* A065642: least k > m with the same radical; m = r * k0, search next smooth k */
static void s333_A065642(s333_vec *v)
{
    size_t np = 0;
    for (size_t i = 0; i < v->len; i++) if (v->e[i]) np++;
    if (np == 0) return;
    uint32_t *pidx = (uint32_t *)malloc(np * sizeof(uint32_t));
    uint32_t *cnt = (uint32_t *)malloc(np * sizeof(uint32_t));
    uint32_t *km = (uint32_t *)calloc(v->len, sizeof(uint32_t));
    s333_ensure(v->len);
    np = 0;
    for (size_t i = 0; i < v->len; i++)
        if (v->e[i]) { pidx[np++] = (uint32_t)i; km[i] = v->e[i] - 1; }

    s333_bn k; s333_bn_init(&k);
    s333_from_vec(&k, km, v->len);
    free(km);

    bool found = false;
    if (k.n <= 2) {
        uint64_t k64 = k.d[0];
        if (k.n == 2) k64 |= (uint64_t)k.d[1] << 32;
        while (k64 < (1ull << 62)) {
            k64++;
            uint64_t t = k64;
            for (size_t j = 0; j < np; j++) {
                uint32_t p = s333_pl[pidx[j]];
                cnt[j] = 0;
                while (t % p == 0) { t /= p; cnt[j]++; }
            }
            if (t == 1) { found = true; break; }
        }
        if (!found) {
            k.d[0] = (uint32_t)k64; k.d[1] = (uint32_t)(k64 >> 32); k.n = 2;
        }
    }
    if (!found) {
        s333_bn t; s333_bn_init(&t);
        for (;;) {
            s333_bn_add1(&k);
            s333_bn_copy(&t, &k);
            for (size_t j = 0; j < np; j++) {
                uint32_t p = s333_pl[pidx[j]];
                cnt[j] = 0;
                while (s333_bn_mod_small(&t, p) == 0) { s333_bn_div_small(&t, p); cnt[j]++; }
            }
            if (s333_bn_is_one(&t)) break;
        }
        s333_bn_free(&t);
    }
    for (size_t j = 0; j < np; j++) v->e[pidx[j]] = cnt[j] + 1;
    s333_bn_free(&k);
    free(pidx);
    free(cnt);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    s333_vec v;
    v.e = (uint32_t *)calloc(1, sizeof(uint32_t));
    v.e[0] = 1; v.len = 1;               /* value 2 */
    int top = 63;
    while (((n >> top) & 1) == 0) top--;
    for (int b = top - 1; b >= 0; b--) {
        if ((n >> b) & 1) s333_A065642(&v);
        else s333_A019565(&v);
    }
    /* A048675: sum e_i * 2^i (0-based prime index) */
    seq_t sum = 0, pw = 1;
    for (size_t i = 0; i < v.len; i++) {
        if (v.e[i]) sum += pw * (seq_t)v.e[i];
        pw *= 2;
    }
    free(v.e);
    return sum;
}
