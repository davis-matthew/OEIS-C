/*
 * A144808  Decimal expansion of the constant
 *          3.242214032005686241449842754211782... arising in A144784.
 * https://oeis.org/A144808
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  cons, nonn
 * Formula:   a(n) = n-th decimal digit of c = lim_{m->oo} (A144784(m) -
 *            1/2)^(1/2^m), with A144784(1) = 11, A144784(k+1) = A144784(k)^2
 *            - A144784(k) + 1; c = 3.2422140320... Computed with a private
 *            multiprecision fixed-point square-root loop
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

typedef struct { uint32_t *d; size_t n; } C144808_Big;

static C144808_Big c144808_alloc(size_t n)
{
    C144808_Big r;
    if (n == 0) n = 1;
    r.d = (uint32_t *)calloc(n, sizeof(uint32_t));
    r.n = n;
    return r;
}
static void c144808_free(C144808_Big *a)
{
    free(a->d);
    a->d = NULL;
    a->n = 0;
}
static void c144808_trim(C144808_Big *a)
{
    while (a->n > 1 && a->d[a->n - 1] == 0) a->n--;
}
static C144808_Big c144808_from_u64(uint64_t x)
{
    C144808_Big r = c144808_alloc(2);
    r.d[0] = (uint32_t)x;
    r.d[1] = (uint32_t)(x >> 32);
    c144808_trim(&r);
    return r;
}
static C144808_Big c144808_mul(const C144808_Big *a, const C144808_Big *b)
{
    C144808_Big r = c144808_alloc(a->n + b->n);
    for (size_t i = 0; i < a->n; i++) {
        uint64_t ai = a->d[i], carry = 0;
        if (ai == 0) continue;
        for (size_t j = 0; j < b->n; j++) {
            uint64_t cur = ai * b->d[j] + r.d[i + j] + carry;
            r.d[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        r.d[i + b->n] = (uint32_t)carry;
    }
    c144808_trim(&r);
    return r;
}
static C144808_Big c144808_shr_limbs(const C144808_Big *a, size_t k)
{
    if (k >= a->n) return c144808_alloc(1);
    C144808_Big r = c144808_alloc(a->n - k);
    for (size_t i = 0; i < r.n; i++) r.d[i] = a->d[i + k];
    c144808_trim(&r);
    return r;
}
static C144808_Big c144808_shl_limbs(const C144808_Big *a, size_t k)
{
    C144808_Big r = c144808_alloc(a->n + k);
    for (size_t i = 0; i < a->n; i++) r.d[i + k] = a->d[i];
    c144808_trim(&r);
    return r;
}
static C144808_Big c144808_shl_bits(const C144808_Big *a, size_t bits)
{
    size_t limbs = bits / 32;
    unsigned b = (unsigned)(bits % 32);
    C144808_Big r = c144808_alloc(a->n + limbs + 1);
    for (size_t i = 0; i < a->n; i++) {
        r.d[i + limbs] |= a->d[i] << b;
        if (b) r.d[i + limbs + 1] |= a->d[i] >> (32 - b);
    }
    c144808_trim(&r);
    return r;
}
static C144808_Big c144808_shr1(const C144808_Big *a)
{
    C144808_Big r = c144808_alloc(a->n);
    for (size_t i = 0; i < a->n; i++)
        r.d[i] = (a->d[i] >> 1) | (i + 1 < a->n ? (a->d[i + 1] << 31) : 0);
    c144808_trim(&r);
    return r;
}
/* requires a >= b and a->n >= b->n */
static C144808_Big c144808_sub(const C144808_Big *a, const C144808_Big *b)
{
    C144808_Big r = c144808_alloc(a->n);
    int64_t borrow = 0;
    for (size_t i = 0; i < a->n; i++) {
        int64_t cur = (int64_t)a->d[i] - (i < b->n ? (int64_t)b->d[i] : 0) - borrow;
        if (cur < 0) { cur += ((int64_t)1 << 32); borrow = 1; }
        else borrow = 0;
        r.d[i] = (uint32_t)cur;
    }
    c144808_trim(&r);
    return r;
}
static C144808_Big c144808_add_u32(const C144808_Big *a, uint32_t v)
{
    C144808_Big r = c144808_alloc(a->n + 1);
    uint64_t carry = v;
    for (size_t i = 0; i < a->n; i++) {
        uint64_t cur = (uint64_t)a->d[i] + carry;
        r.d[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
    r.d[a->n] = (uint32_t)carry;
    c144808_trim(&r);
    return r;
}
static size_t c144808_bits(const C144808_Big *a)
{
    uint32_t t = a->d[a->n - 1];
    size_t b = 0;
    while (t) { b++; t >>= 1; }
    return (a->n - 1) * 32 + b;
}

/* top q limbs of M (length len), as an integer scaled 2^(32q) relative to M/2^(32 len) */
static C144808_Big c144808_top(const uint32_t *M, size_t len, size_t q)
{
    C144808_Big r = c144808_alloc(q);
    for (size_t i = 0; i < q; i++) {
        long idx = (long)len - (long)q + (long)i;
        r.d[i] = idx >= 0 ? M[idx] : 0;
    }
    return r;
}

static C144808_Big c144808_newton(const uint32_t *M, size_t len, size_t P, C144808_Big r)
{
    C144808_Big mq = c144808_top(M, len, P + 2);
    C144808_Big r2 = c144808_mul(&r, &r);
    C144808_Big r2s = (P >= 2) ? c144808_shr_limbs(&r2, P - 2) : c144808_shl_limbs(&r2, 2 - P);
    C144808_Big t = c144808_mul(&mq, &r2s);
    C144808_Big u = c144808_shr_limbs(&t, P + 4);
    size_t tn = (u.n > P + 1 ? u.n : P + 1) + 1;
    C144808_Big T = c144808_alloc(tn);
    T.d[P] = 3;
    C144808_Big w = c144808_sub(&T, &u);
    C144808_Big rn = c144808_mul(&r, &w);
    C144808_Big rs = c144808_shr_limbs(&rn, P);
    C144808_Big out = c144808_shr1(&rs);
    c144808_free(&mq); c144808_free(&r2); c144808_free(&r2s); c144808_free(&t);
    c144808_free(&u); c144808_free(&T); c144808_free(&w); c144808_free(&rn);
    c144808_free(&rs); c144808_free(&r);
    return out;
}

/* approx 1/sqrt(m), m = M / 2^(32 len), as integer scaled 2^(32P) */
static C144808_Big c144808_rsqrt(const uint32_t *M, size_t len, size_t P)
{
    C144808_Big r;
    if (P <= 2) {
        double md = 0.0;
        for (int i = 0; i < 4; i++) {
            long idx = (long)len - 1 - i;
            if (idx >= 0) md += ldexp((double)M[idx], -32 * (i + 1));
        }
        double rd = 1.0 / sqrt(md);
        int e;
        double f = frexp(rd, &e);
        uint64_t mant = (uint64_t)ldexp(f, 53);
        long sh = (long)e - 53 + 32 * (long)P;
        if (sh < 0) { mant >>= (-sh); sh = 0; }
        C144808_Big base = c144808_from_u64(mant);
        r = c144808_shl_bits(&base, (size_t)sh);
        c144808_free(&base);
    } else {
        size_t p2 = (P >= 4) ? P / 2 + 1 : (P + 1) / 2;
        C144808_Big r0 = c144808_rsqrt(M, len, p2);
        r = c144808_shl_limbs(&r0, P - p2);
        c144808_free(&r0);
    }
    return c144808_newton(M, len, P, r);
}

/* floor(sqrt(v * 2^(32F))) where v is a fixed-point value scaled by 2^(32F) */
static C144808_Big c144808_sqrt_fix(const C144808_Big *v, size_t F)
{
    C144808_Big Np = c144808_shl_limbs(v, F);
    size_t h = (Np.n + 1) / 2;
    size_t len = 2 * h;
    uint32_t *M = (uint32_t *)calloc(len, sizeof(uint32_t));
    for (size_t i = 0; i < Np.n; i++) M[i] = Np.d[i];
    c144808_free(&Np);
    size_t P = h + 2;
    C144808_Big r = c144808_rsqrt(M, len, P);
    C144808_Big mq = c144808_top(M, len, P + 2);
    C144808_Big prod = c144808_mul(&mq, &r);
    C144808_Big R = c144808_shr_limbs(&prod, h + 6);
    c144808_free(&mq); c144808_free(&r); c144808_free(&prod);
    free(M);
    return R;
}

static uint8_t *c144808_dig = NULL;
static size_t c144808_len = 0;

static void c144808_compute(size_t target)
{
    size_t Dfrac = target + 25;
    size_t F = (Dfrac * 34 / 10) / 32 + 4;

    C144808_Big a = c144808_from_u64(11);
    int m = 1;
    while (c144808_bits(&a) < (Dfrac + 6) * 17 / 10 + 8) {
        C144808_Big sq = c144808_mul(&a, &a);
        C144808_Big t = c144808_sub(&sq, &a);
        C144808_Big t2 = c144808_add_u32(&t, 1);
        c144808_free(&sq); c144808_free(&t); c144808_free(&a);
        a = t2;
        m++;
    }
    C144808_Big twoa = c144808_shl_bits(&a, 1);
    C144808_Big one = c144808_from_u64(1);
    C144808_Big b2 = c144808_sub(&twoa, &one);
    C144808_Big v = c144808_shl_bits(&b2, 32 * F - 1);
    c144808_free(&a); c144808_free(&twoa); c144808_free(&one); c144808_free(&b2);

    for (int k = 0; k < m; k++) {
        C144808_Big nv = c144808_sqrt_fix(&v, F);
        c144808_free(&v);
        v = nv;
    }

    uint8_t *dig = (uint8_t *)malloc(Dfrac + 16);
    uint32_t *f = (uint32_t *)calloc(F, sizeof(uint32_t));
    for (size_t i = 0; i < F && i < v.n; i++) f[i] = v.d[i];
    dig[0] = (uint8_t)(v.n > F ? v.d[F] : 0);
    size_t cnt = 1;
    while (cnt < Dfrac + 1) {
        uint64_t carry = 0;
        for (size_t i = 0; i < F; i++) {
            uint64_t cur = (uint64_t)f[i] * 1000000000ULL + carry;
            f[i] = (uint32_t)cur;
            carry = cur >> 32;
        }
        uint32_t chunk = (uint32_t)carry;
        for (int j = 8; j >= 0; j--) {
            dig[cnt + (size_t)j] = (uint8_t)(chunk % 10);
            chunk /= 10;
        }
        cnt += 9;
    }
    free(f);
    c144808_free(&v);
    free(c144808_dig);
    c144808_dig = dig;
    c144808_len = target;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if ((size_t)n > c144808_len) {
        size_t target = (size_t)n;
        if (target < 2 * c144808_len) target = 2 * c144808_len;
        if (target < 100) target = 100;
        c144808_compute(target);
    }
    return (seq_t)c144808_dig[n - 1];
}
