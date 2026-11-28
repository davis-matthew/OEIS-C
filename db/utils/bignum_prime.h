/* bignum_prime: strong-probable-prime test for a bn (bignum.h).  Values below
 * 2^64 get the deterministic 64-bit Miller-Rabin; larger ones trial division by
 * the primes below 1000 and Miller-Rabin to the first 16 prime bases in
 * Montgomery arithmetic (deterministic below 3.3e24, no counterexample known
 * at any size).
 * Shared helper of the OEIS-C database (db/utils). */
#ifndef OEISC_UTILS_BIGNUM_PRIME_H
#define OEISC_UTILS_BIGNUM_PRIME_H
#include <stdint.h>
#include <stdlib.h>
#include "bignum.h"

static void bnp_mont_mul(uint32_t *r, const uint32_t *x, const uint32_t *y,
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

static int bnp_eq(const uint32_t *x, const uint32_t *y, int s)
{
    for (int j = 0; j < s; j++) if (x[j] != y[j]) return 0;
    return 1;
}

/* N odd, s limbs, N[s-1] != 0, N > 64 assumed */
static int bnp_isprime_limbs(const uint32_t *N, int s)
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
        bnp_mont_mul(bm, bm, R2, N, s, ninv, t);    /* base to Montgomery form */
        for (int j = 0; j < s; j++) x[j] = one[j];
        for (int b = nb - 1; b >= 0; b--) {
            bnp_mont_mul(x, x, x, N, s, ninv, t);
            if ((d[b / 32] >> (b % 32)) & 1) bnp_mont_mul(x, x, bm, N, s, ninv, t);
        }
        if (bnp_eq(x, one, s) || bnp_eq(x, mone, s)) continue;
        int ok = 0;
        for (int r = 1; r < e && !ok; r++) {
            bnp_mont_mul(x, x, x, N, s, ninv, t);
            if (bnp_eq(x, mone, s)) ok = 1;
        }
        if (!ok) prime = 0;
    }
    free(one); free(mone); free(x); free(bm); free(R2); free(t); free(d);
    return prime;
}

static int bnp_u64_isprime(uint64_t n)
{
    static const uint64_t B[7] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    if (n < 2) return 0;
    if (n < 50) { for (uint64_t q = 2; q * q <= n; q++) if (n % q == 0) return 0; return 1; }
    if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0) return 0;
    uint64_t d = n - 1;
    int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }
    for (int i = 0; i < 7; i++) {
        uint64_t a = B[i] % n, x = 1, b = a, e = d;
        if (!a) continue;
        while (e) { if (e & 1) x = (unsigned __int128)x * b % n; b = (unsigned __int128)b * b % n; e >>= 1; }
        if (x == 1 || x == n - 1) continue;
        int ok = 0;
        for (int r = 1; r < s && !ok; r++) { x = (unsigned __int128)x * x % n; if (x == n - 1) ok = 1; }
        if (!ok) return 0;
    }
    return 1;
}

static int bn_isprime(const bn *x)
{
    if (bn_fits_u64(x)) return bnp_u64_isprime(bn_low_u64(x));
    if (!bn_is_odd(x)) return 0;
    for (uint32_t p = 3; p < 1000; p += 2) {
        int pr = 1;
        for (uint32_t q = 3; q * q <= p; q += 2) if (p % q == 0) { pr = 0; break; }
        if (pr && bn_mod_u32(x, p) == 0) return 0;
    }
    return bnp_isprime_limbs(x->d, x->n);
}

#endif
