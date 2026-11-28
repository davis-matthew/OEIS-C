/*
 * A074385  Square root of sum of divisors, when it is a square.
 * https://oeis.org/A074385
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = sqrt(sigma(k)) where k is the n-th number with sigma(k) a
 *            perfect square (A006532); computed by a segmented sieve of sigma
 * Range:     u8 n <= 523, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static uint64_t *A074385_terms = NULL;
static size_t A074385_nterms = 0, A074385_tcap = 0;
static uint64_t A074385_next_lo = 1;

static uint32_t *A074385_primes = NULL;
static size_t A074385_nprimes = 0;
static uint64_t A074385_prime_lim = 0;

#define A074385_BLOCK 262144

static void A074385_ensure_primes(uint64_t lim) {
    if (lim <= A074385_prime_lim) return;
    uint64_t nl = A074385_prime_lim * 2;
    if (nl < lim) nl = lim;
    if (nl < 1024) nl = 1024;
    char *comp = (char *)calloc((size_t)nl + 1, 1);
    free(A074385_primes);
    A074385_primes = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)nl / 2 + 16));
    A074385_nprimes = 0;
    for (uint64_t i = 2; i <= nl; i++) {
        if (!comp[i]) {
            A074385_primes[A074385_nprimes++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= nl; j += i) comp[j] = 1;
        }
    }
    free(comp);
    A074385_prime_lim = nl;
}

static uint64_t A074385_isqrt(uint64_t x) {
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static void A074385_push(uint64_t v) {
    if (A074385_nterms == A074385_tcap) {
        A074385_tcap = A074385_tcap ? A074385_tcap * 2 : 1024;
        A074385_terms = (uint64_t *)realloc(A074385_terms, sizeof(uint64_t) * A074385_tcap);
    }
    A074385_terms[A074385_nterms++] = v;
}

static void A074385_sieve_block(void) {
    static uint64_t rem[A074385_BLOCK], sig[A074385_BLOCK];
    uint64_t lo = A074385_next_lo, hi = lo + A074385_BLOCK;
    uint64_t top = hi - 1;
    uint64_t sq = A074385_isqrt(top);
    A074385_ensure_primes(sq + 1);
    for (size_t i = 0; i < A074385_BLOCK; i++) {
        rem[i] = lo + i;
        sig[i] = 1;
    }
    for (size_t pi = 0; pi < A074385_nprimes; pi++) {
        uint64_t p = A074385_primes[pi];
        if (p > sq) break;
        uint64_t start = ((lo + p - 1) / p) * p;
        for (uint64_t m = start; m < hi; m += p) {
            size_t idx = (size_t)(m - lo);
            uint64_t r = rem[idx], pe = 1, s = 1;
            while (r % p == 0) {
                r /= p;
                pe *= p;
                s += pe;
            }
            rem[idx] = r;
            sig[idx] *= s;
        }
    }
    for (size_t i = 0; i < A074385_BLOCK; i++) {
        uint64_t s = sig[i];
        if (rem[i] > 1) s *= rem[i] + 1;
        uint64_t r = A074385_isqrt(s);
        if (r * r == s) A074385_push(r);
    }
    A074385_next_lo = hi;
}

seq_t a(idx_t n) {
    while (A074385_nterms < (size_t)n) A074385_sieve_block();
    return (seq_t)A074385_terms[n - 1];
}
