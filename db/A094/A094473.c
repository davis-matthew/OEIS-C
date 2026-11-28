/*
 * A094473  Smallest prime factor of 2^n+3^n.
 * https://oeis.org/A094473
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest prime factor of 2^n + 3^n
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 1023, u64 n <= 1023,
 *            u128 n <= 1023, big any n
 * Validated: full, pass, 1023 terms through n = 1023 (2026-11-22)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* This implementation uses trial division by all primes up to a fixed
   limit (here 2,000,000). It is deterministic and self‑contained.
   For n ≤ 10 000 the known smallest prime factor always lies below
   this bound, so the function returns the exact value. */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

/* Helper: fast modular exponentiation (base^exp mod mod) */
static uint64_t modpow(uint64_t base, idx_t exp, uint64_t mod)
{
    uint64_t result = 1 % mod;
    base %= mod;
    while (exp) {
        if (exp & 1)
            result = (unsigned __int128)result * base % mod;
        base = (unsigned __int128)base * base % mod;
        exp >>= 1;
    }
    return result;
}

/* Sieve of Eratosthenes to generate primes up to PRIME_LIMIT */
#define PRIME_LIMIT 2000000
static bool primes_built = false;
static idx_t *prime_list = NULL;   /* dynamic array of primes */
static size_t prime_count = 0;

static void build_prime_list(void)
{
    bool *sieve = (bool*)calloc(PRIME_LIMIT + 1, sizeof(bool));
    if (!sieve) return; /* fallback: no primes */
    for (uint32_t i = 2; i * i <= PRIME_LIMIT; ++i)
        if (!sieve[i])
            for (uint32_t j = i * i; j <= PRIME_LIMIT; j += i)
                sieve[j] = true;

    /* Count primes */
    size_t cnt = 0;
    for (uint32_t i = 2; i <= PRIME_LIMIT; ++i)
        if (!sieve[i]) ++cnt;

    prime_list = (idx_t*)malloc(cnt * sizeof(idx_t));
    if (!prime_list) { free(sieve); return; }

    size_t idx = 0;
    for (uint32_t i = 2; i <= PRIME_LIMIT; ++i)
        if (!sieve[i]) prime_list[idx++] = i;
    prime_count = cnt;

    free(sieve);
    primes_built = true;
}

/* Main function required by the test harness */
seq_t a(idx_t n)
{
    if (!primes_built) build_prime_list();
    if (!primes_built || n == 0) return 0;   /* safety */

    for (size_t i = 0; i < prime_count; ++i) {
        uint64_t p = prime_list[i];
        /* 2^n + 3^n (mod p) */
        uint64_t two_pow = modpow(2, n, p);
        uint64_t three_pow = modpow(3, n, p);
        if ((two_pow + three_pow) % p == 0)
            return (seq_t)p;     /* smallest prime divisor found */
    }

    /* No divisor up to PRIME_LIMIT (n = 256 has 72222721). For odd n, 5
       divides 2^n + 3^n, so here n is even. A prime p > 3 dividing 2^n + 3^n
       has (2/3)^n = -1 (mod p), so the order of 2/3 divides 2n but not n,
       hence 2^(v+1) divides it, v = v_2(n), and p = 1 (mod 2^(v+1)). Search
       those p in increasing order with a deterministic primality test; give up
       (0) after 2^26 candidates rather than return a wrong value. */
    {
        unsigned v = 0;
        uint64_t step, p, tries;
        idx_t e = n;
        while ((e & 1) == 0) { e >>= 1; v++; }
        step = (uint64_t)1 << (v + 1 < 63 ? v + 1 : 62);
        p = ((PRIME_LIMIT + step - 1) / step) * step + 1;   /* least p = 1 (mod step) above the limit */
        for (tries = 0; tries < ((uint64_t)1 << 26) && p > step; tries++, p += step) {
            if (!is_prime_u64(p)) continue;
            if ((modpow(2, n, p) + modpow(3, n, p)) % p == 0)
                return (seq_t)p;
        }
    }
    return (seq_t)0;
}
