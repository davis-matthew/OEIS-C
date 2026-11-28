/*
 * A231820  Least positive k such that n*k! - 1 is a prime, or 0 if no such k
 *          exists.
 * https://oeis.org/A231820
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with n*k! - 1 prime (unbounded search)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
/* big build: GMP's BPSW-based test */
seq_t a(idx_t n)
{
    mpz_class v = (unsigned long)n;
    for (unsigned long k = 1;; k++) {
        v *= k;
        mpz_class c = v - 1;
        if (c >= 2 && mpz_probab_prime_p(c.get_mpz_t(), 30)) return (seq_t)(long)k;
    }
}
#else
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

/* Miller-Rabin on a multi-limb odd number (32-bit limbs, little-endian),
   Montgomery (CIOS) arithmetic.  Strong-probable-prime test to the first 16
   prime bases. */
static void mont_mul(uint32_t *r, const uint32_t *x, const uint32_t *y,
                     const uint32_t *N, int s, uint32_t ninv, uint32_t *t)
{
    for (int i = 0; i < s + 2; i++) t[i] = 0;
    for (int i = 0; i < s; i++) {
        uint64_t c = 0;
        for (int j = 0; j < s; j++) {
            c += (uint64_t)t[j] + (uint64_t)x[j] * y[i];
            t[j] = (uint32_t)c; c >>= 32;
        }
        c += t[s]; t[s] = (uint32_t)c; t[s + 1] = (uint32_t)(c >> 32);
        uint32_t m = t[0] * ninv;
        c = (uint64_t)t[0] + (uint64_t)m * N[0];
        c >>= 32;
        for (int j = 1; j < s; j++) {
            c += (uint64_t)t[j] + (uint64_t)m * N[j];
            t[j - 1] = (uint32_t)c; c >>= 32;
        }
        c += t[s]; t[s - 1] = (uint32_t)c; c >>= 32;
        t[s] = t[s + 1] + (uint32_t)c;
    }
    /* conditional subtract */
    int ge = t[s] != 0;
    if (!ge) {
        ge = 1;
        for (int j = s - 1; j >= 0; j--) if (t[j] != N[j]) { ge = t[j] > N[j]; break; }
    }
    if (ge) {
        int64_t b = 0;
        for (int j = 0; j < s; j++) {
            int64_t v = (int64_t)t[j] - N[j] - b;
            b = v < 0; r[j] = (uint32_t)(v + (b ? ((int64_t)1 << 32) : 0));
        }
    } else
        for (int j = 0; j < s; j++) r[j] = t[j];
}

static int bp_eq(const uint32_t *x, const uint32_t *y, int s)
{
    for (int j = 0; j < s; j++) if (x[j] != y[j]) return 0;
    return 1;
}

/* N odd, s limbs, N[s-1] != 0, N > 64 assumed */
static int bp_isprime(const uint32_t *N, int s)
{
    static const uint32_t B[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    for (int i = 0; i < 16; i++) {            /* trial by the bases */
        uint64_t r = 0;
        for (int j = s - 1; j >= 0; j--) r = ((r << 32) | N[j]) % B[i];
        if (r == 0) return 0;
    }
    uint32_t ninv = 1;                          /* -N^-1 mod 2^32 */
    for (int i = 0; i < 5; i++) ninv *= 2 - N[0] * ninv;
    ninv = (uint32_t)0 - ninv;
    size_t sz = (size_t)(s + 2) * sizeof(uint32_t);
    uint32_t *one = (uint32_t *)calloc(1, sz), *mone = (uint32_t *)calloc(1, sz),
             *x = (uint32_t *)calloc(1, sz), *bm = (uint32_t *)calloc(1, sz),
             *R2 = (uint32_t *)calloc(1, sz), *t = (uint32_t *)calloc(1, sz + 8),
             *d = (uint32_t *)calloc(1, sz);
    /* R mod N via doubling 1 (32*s times), then R2 = R*R mod N by doubling R 32*s more times */
    uint32_t *acc = R2;
    acc[0] = 1;
    for (int it = 0; it < 64 * s; it++) {
        uint32_t carry = 0;
        for (int j = 0; j < s; j++) { uint32_t v = acc[j]; acc[j] = (v << 1) | carry; carry = v >> 31; }
        int ge = carry != 0;
        if (!ge) { ge = 1; for (int j = s - 1; j >= 0; j--) if (acc[j] != N[j]) { ge = acc[j] > N[j]; break; } }
        if (ge) { int64_t b = 0; for (int j = 0; j < s; j++) { int64_t v = (int64_t)acc[j] - N[j] - b; b = v < 0; acc[j] = (uint32_t)(v + (b ? ((int64_t)1 << 32) : 0)); } }
        if (it == 32 * s - 1) for (int j = 0; j < s; j++) one[j] = acc[j];   /* R mod N = Montgomery 1 */
    }
    /* Montgomery -1 = N - one */
    { int64_t b = 0; for (int j = 0; j < s; j++) { int64_t v = (int64_t)N[j] - one[j] - b; b = v < 0; mone[j] = (uint32_t)(v + (b ? ((int64_t)1 << 32) : 0)); } }
    /* d = (N-1) / 2^e */
    for (int j = 0; j < s; j++) d[j] = N[j];
    d[0] -= 1;                                   /* N odd: no borrow */
    int e = 0;
    while (!(d[0] & 1)) {
        for (int j = 0; j < s; j++) d[j] = (d[j] >> 1) | (j + 1 < s ? d[j + 1] << 31 : 0);
        e++;
    }
    int nb = 32 * s;
    while (nb > 0 && !((d[(nb - 1) / 32] >> ((nb - 1) % 32)) & 1)) nb--;
    int prime = 1;
    for (int i = 0; i < 16 && prime; i++) {
        for (int j = 0; j < s; j++) bm[j] = 0;
        bm[0] = B[i];
        mont_mul(bm, bm, R2, N, s, ninv, t);    /* base to Montgomery form */
        for (int j = 0; j < s; j++) x[j] = one[j];
        for (int b = nb - 1; b >= 0; b--) {
            mont_mul(x, x, x, N, s, ninv, t);
            if ((d[b / 32] >> (b % 32)) & 1) mont_mul(x, x, bm, N, s, ninv, t);
        }
        if (bp_eq(x, one, s) || bp_eq(x, mone, s)) continue;
        int ok = 0;
        for (int r = 1; r < e && !ok; r++) {
            mont_mul(x, x, x, N, s, ninv, t);
            if (bp_eq(x, mone, s)) ok = 1;
        }
        if (!ok) prime = 0;
    }
    free(one); free(mone); free(x); free(bm); free(R2); free(t); free(d);
    return prime;
}

static uint32_t bn_modsmall(const bn *x, uint32_t m)
{
    uint64_t r = 0;
    for (int i = x->n - 1; i >= 0; i--) r = ((r << 32) | x->d[i]) % m;
    return (uint32_t)r;
}

/* primality of a bn: exact trial division when < 2^32, else trial division
   by primes < 3000 and Miller-Rabin to 16 bases (deterministic below 3.3e24;
   no counterexample is known at any size). */
static int isprime_bn(const bn *x)
{
    if (x->n == 0) return 0;
    if (x->n == 1) {
        uint32_t v = x->d[0];
        if (v < 2) return 0;
        for (uint32_t d = 2; (uint64_t)d * d <= v; d++) if (v % d == 0) return 0;
        return 1;
    }
    if (!(x->d[0] & 1)) return 0;
    for (uint32_t p = 3; p < 3000; p += 2) {
        int pr = 1;
        for (uint32_t q = 3; q * q <= p; q += 2) if (p % q == 0) { pr = 0; break; }
        if (pr && bn_modsmall(x, p) == 0) return 0;
    }
    return bp_isprime(x->d, x->n);
}

seq_t a(idx_t n)
{
    bn v = {0}, c = {0}, one = {0};
    bn_set(&v, (uint64_t)n);
    bn_set(&one, 1);
    for (uint32_t k = 1;; k++) {
        bn_mulsmall(&v, k);
        bn_copy(&c, &v);
        bn_sub(&c, &one);
        if (isprime_bn(&c)) { bn_free(&v); bn_free(&c); bn_free(&one); return (seq_t)k; }
    }
}
#endif
