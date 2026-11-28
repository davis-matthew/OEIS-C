/*
 * A228648  G.f.: exp( Sum_{n>=1} A001609(n^2)*x^n/n ), where the l.g.f. of
 *          A001609 is -log(1-x-x^3).
 * https://oeis.org/A228648
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * Sum_{k=1..n} A001609(k^2) * a(n-k), a(0) = 1,
 *            where A001609(m) = A001609(m-1) + A001609(m-3), A001609(1) = 1,
 *            A001609(2) = 1, A001609(3) = 4. For fixed-width seq_t the
 *            recurrence runs modulo three large primes and the result is
 *            rebuilt by CRT (Garner), so oversized intermediate val...
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 7, u64 n <= 11, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t A228648_mulmod(uint64_t a, uint64_t b, uint64_t p) {
    return (uint64_t)(((unsigned __int128)a * b) % p);
}

static uint64_t A228648_powmod(uint64_t b, uint64_t e, uint64_t p) {
    uint64_t r = 1 % p;
    b %= p;
    while (e) {
        if (e & 1) r = A228648_mulmod(r, b, p);
        b = A228648_mulmod(b, b, p);
        e >>= 1;
    }
    return r;
}

static uint64_t A228648_inv(uint64_t a, uint64_t p) {
    return A228648_powmod(a % p, p - 2, p);
}

/* a(n) mod prime p (p > n) */
static uint64_t A228648_mod(idx_t n, uint64_t p) {
    idx_t m = n * n;
    uint64_t *b = (uint64_t *)malloc((size_t)(m + 4) * sizeof(uint64_t));
    b[0] = 0; b[1] = 1; b[2] = 1; b[3] = 4 % p;
    for (idx_t i = 4; i <= m; i++) {
        uint64_t s = b[i - 1] + b[i - 3];
        if (s >= p || s < b[i - 1]) s -= p;
        b[i] = s;
    }
    uint64_t *c = (uint64_t *)malloc((size_t)(n + 1) * sizeof(uint64_t));
    for (idx_t k = 1; k <= n; k++) c[k] = b[k * k];
    free(b);
    uint64_t *f = (uint64_t *)malloc((size_t)(n + 1) * sizeof(uint64_t));
    f[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        uint64_t s = 0;
        for (idx_t k = 1; k <= i; k++) {
            uint64_t t = A228648_mulmod(c[k], f[i - k], p);
            s = (s >= p - t) ? s - (p - t) : s + t;
        }
        f[i] = A228648_mulmod(s, A228648_inv((uint64_t)i, p), p);
    }
    uint64_t r = f[n];
    free(c);
    free(f);
    return r;
}

static seq_t A228648_exact(idx_t n) {
    idx_t m = n * n;
    seq_t *b = mem_new(seq_t, (size_t)(m + 4));
    b[1] = 1; b[2] = 1; b[3] = 4;
    for (idx_t i = 4; i <= m; i++) b[i] = b[i - 1] + b[i - 3];
    seq_t *c = mem_new(seq_t, (size_t)(n + 1));
    for (idx_t k = 1; k <= n; k++) c[k] = b[k * k];
    mem_free(b);
    seq_t *f = mem_new(seq_t, (size_t)(n + 1));
    f[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        seq_t s = 0;
        for (idx_t k = 1; k <= i; k++) s += c[k] * f[i - k];
        f[i] = s / (seq_t)i;
    }
    seq_t r = f[n];
    mem_free(c);
    mem_free(f);
    return r;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;

    /* Detect whether seq_t is a fixed-width (wrapping) type. */
    seq_t x = 1;
    int w = 0;
    while (w < 400 && x != 0) { x *= 2; w++; }
    if (w >= 400) return A228648_exact(n);   /* arbitrary precision */

    /* Fixed width (<= 128 bits): multi-modular + Garner, product of primes > 2^128. */
    const uint64_t P[3] = { 2305843009213693951ULL,      /* 2^61 - 1  */
                            9223372036854775783ULL,      /* 2^63 - 25 */
                            18446744073709551557ULL };   /* 2^64 - 59 */
    uint64_t r[3], d[3];
    for (int j = 0; j < 3; j++) r[j] = A228648_mod(n, P[j]);

    for (int j = 0; j < 3; j++) {
        /* value of the partial reconstruction modulo P[j] */
        uint64_t v = 0, prod = 1 % P[j];
        for (int t = 0; t < j; t++) {
            v = (v + A228648_mulmod(d[t] % P[j], prod, P[j])) % P[j];
            prod = A228648_mulmod(prod, P[t] % P[j], P[j]);
        }
        uint64_t diff = (r[j] >= v) ? r[j] - v : P[j] - (v - r[j]);
        d[j] = A228648_mulmod(diff, A228648_inv(prod, P[j]), P[j]);
    }

    seq_t res = 0, mult = 1;
    for (int j = 0; j < 3; j++) {
        res += (seq_t)d[j] * mult;
        mult *= (seq_t)P[j];
    }
    return res;
}
