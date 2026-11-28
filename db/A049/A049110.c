/*
 * A049110  Number of divisors of A006601(n).
 * https://oeis.org/A049110
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000005(A006601(n)); A006601 found by segmented
 *            divisor-count sieve, then d(k) by trial division
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A006601_BLK 65536

static uint32_t *A006601_primes = NULL;
static uint64_t A006601_nprimes = 0;
static uint64_t A006601_plim = 0;

static void A006601_make_primes(uint64_t lim) {
    uint64_t i, j;
    char *s = (char *)calloc(lim + 1, 1);
    free(A006601_primes);
    A006601_primes = (uint32_t *)malloc((lim / 2 + 2) * sizeof(uint32_t));
    A006601_nprimes = 0;
    for (i = 2; i <= lim; i++) {
        if (!s[i]) {
            A006601_primes[A006601_nprimes++] = (uint32_t)i;
            for (j = i * i; j <= lim; j += i) s[j] = 1;
        }
    }
    free(s);
    A006601_plim = lim;
}

static uint64_t A006601_a(uint64_t n) {
    static uint64_t *cache = NULL;
    static uint64_t cache_cap = 0;
    static uint64_t found = 0;
    static uint64_t next_lo = 1;
    static uint64_t prev_d = 0;
    static uint64_t run = 0;
    static uint64_t rem[A006601_BLK];
    static uint32_t dv[A006601_BLK];

    if (n < 1) return 0;
    if (cache_cap == 0) {
        cache_cap = 64;
        cache = (uint64_t *)malloc(cache_cap * sizeof(uint64_t));
    }
    if (A006601_plim == 0) A006601_make_primes(1 << 16);

    while (found < n) {
        uint64_t lo = next_lo, hi = lo + A006601_BLK - 1, j, pi;
        while (A006601_plim * A006601_plim < hi) A006601_make_primes(A006601_plim * 2);
        for (j = 0; j < A006601_BLK; j++) {
            rem[j] = lo + j;
            dv[j] = 1;
        }
        for (pi = 0; pi < A006601_nprimes; pi++) {
            uint64_t p = A006601_primes[pi];
            uint64_t st;
            if (p * p > hi) break;
            st = ((lo + p - 1) / p) * p;
            for (j = st - lo; j < A006601_BLK; j += p) {
                uint64_t m = rem[j];
                uint32_t e = 0;
                while (m % p == 0) {
                    m /= p;
                    e++;
                }
                rem[j] = m;
                dv[j] *= e + 1;
            }
        }
        for (j = 0; j < A006601_BLK; j++) {
            uint64_t d = dv[j];
            if (rem[j] > 1) d *= 2;
            if (d == prev_d) run++;
            else run = 1;
            prev_d = d;
            if (run >= 4) {
                if (found >= cache_cap) {
                    uint64_t nc = cache_cap * 2;
                    cache = (uint64_t *)realloc(cache, nc * sizeof(uint64_t));
                    cache_cap = nc;
                }
                cache[found++] = lo + j - 3;
            }
        }
        next_lo = hi + 1;
    }
    return cache[n - 1];
}

static uint64_t A000005_a(uint64_t m) {
    uint64_t result = 1, p;
    if (m == 0) return 0;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            result *= (e + 1);
        }
    }
    if (m > 1) result *= 2;
    return result;
}

seq_t a(idx_t n) {
    return (seq_t)A000005_a(A006601_a((uint64_t)n));
}
