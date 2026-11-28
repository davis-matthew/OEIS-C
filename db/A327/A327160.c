/*
 * A327160  Number of positive integers that are reachable from n with some
 *          combination of transitions x -> usigma(x)-x and x ->
 *          gcd(x,usigma(x)), where usigma is the sum of unitary divisors of n
 *          (A034448).
 * https://oeis.org/A327160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = |{m > 0 | m is reachable from n by the transitions x ->
 *            usigma(x)-x or x -> gcd(x,usigma(x)) }| (OEIS A327160)
 * Range:     u8 n <= 19865, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-22)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include "../utils/is_prime_u64.h"

static uint32_t *primes = NULL;
static size_t primes_cnt = 0;

/* Simple sieve generating all primes up to LIMIT.  This is called once
   on first use of unitary_sigma.  LIMIT is large enough for n ≤ 10000
   and for numbers produced by the transitions. */
static void init_primes(void)
{
    if (primes != NULL) return;          /* already initialized */

    const size_t LIMIT  = 200000;         /* sqrt of largest expected value */
    bool *is_comp = (bool *)calloc(LIMIT + 1, sizeof(bool));
    if (is_comp == NULL) return;         /* unlikely */

    primes_cnt = 0;
    primes = (uint32_t *)malloc(LIMIT * sizeof(uint32_t));
    if (primes == NULL) { free(is_comp); return; }

    for (uint32_t i = 2; i <= LIMIT; ++i) {
        if (!is_comp[i]) {
            primes[primes_cnt++] = i;
            if ((uint64_t)i * i <= LIMIT)
                for (uint32_t j = i * i; j <= LIMIT; j += i)
                    is_comp[j] = true;
        }
    }
    free(is_comp);
}


static uint64_t A327160_mul(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t A327160_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* Brent-Pollard rho: a nontrivial factor of the odd composite m */
static uint64_t A327160_rho(uint64_t m)
{
    uint64_t c;
    for (c = 1;; c++) {
        uint64_t y = 2, x, g = 1, q = 1, ys = 2, r = 1, k, i;
        do {
            x = y;
            for (i = 0; i < r; i++) y = (A327160_mul(y, y, m) + c) % m;
            for (k = 0; k < r && g == 1; k += 128) {
                ys = y;
                for (i = 0; i < 128 && i < r - k; i++) {
                    y = (A327160_mul(y, y, m) + c) % m;
                    q = A327160_mul(q, x > y ? x - y : y - x, m);
                }
                g = A327160_gcd(q, m);
            }
            r *= 2;
        } while (g == 1);
        if (g == m) {
            do {
                ys = (A327160_mul(ys, ys, m) + c) % m;
                g = A327160_gcd(x > ys ? x - ys : ys - x, m);
            } while (g == 1);
        }
        if (g != m) return g;
    }
}

/* prime factors of m (with repetition) when all exceed LIMIT: at most 3 */
static int A327160_split(uint64_t m, uint64_t *f)
{
    uint64_t d;
    int k;
    if (m == 1) return 0;
    if (is_prime_u64(m)) { f[0] = m; return 1; }
    d = A327160_rho(m);
    k = A327160_split(d, f);
    return k + A327160_split(m / d, f + k);
}

/* Sum of unitary divisors of a 64‑bit integer n.
   For each prime power p^e, the unitary divisors are {1, p^e};
   they contribute 1 + p^e to the product. */
static uint64_t unitary_sigma_uint64(uint64_t n)
{
    init_primes();
    uint64_t result = 1;
    uint64_t m = n;

    for (size_t i = 0; i < primes_cnt && (uint64_t)primes[i] * primes[i] <= m; ++i) {
        uint64_t p = primes[i];
        if (m % p == 0) {
            uint64_t pow = 1;
            while (m % p == 0) {
                m /= p;
                pow *= p;
            }
            result *= (1 + pow);
        }
    }
    if (m > 1) {
        /* every prime factor of m is > LIMIT; m need not be prime (values
           reach 8.9e15 = more than LIMIT^2 from n = 19866, where the old code
           took a composite m for a prime) */
        uint64_t f[4];
        int nf = A327160_split(m, f), i, j;
        for (i = 0; i < nf; i++) {
            uint64_t pw;
            int seen = 0;
            for (j = 0; j < i; j++) if (f[j] == f[i]) seen = 1;
            if (seen) continue;
            pw = 1;
            for (j = 0; j < nf; j++) if (f[j] == f[i]) pw *= f[i];
            result *= (1 + pw);
        }
    }
    return result;
}

/* Euclidean gcd for uint64_t.  Works in O(log min(a,b)). */
static uint64_t gcd_u64(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

/* Helper: linear search for value v in array arr[0..len-1].
   Returns true if found, false otherwise. */
static bool contains(const uint64_t *arr, size_t len, uint64_t v)
{
    for (size_t i = 0; i < len; ++i)
        if (arr[i] == v) return true;
    return false;
}

/* Main sequence function. */
seq_t a(idx_t n)
{
    /* The argument n is guaranteed ≥ 1.  We work in uint64_t for
       all intermediate calculations, since n ≤ 10000 and the
       reachable values never exceed 64 bits for this domain. */
    uint64_t start = (uint64_t)n;

    size_t cap = 16;
    size_t sz  = 0;
    uint64_t *visited = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (visited == NULL) return (seq_t)0;   /* allocation failure */

    visited[sz++] = start;   /* start value is reachable by the empty sequence */

    for (size_t i = 0; i < sz; ++i) {
        uint64_t x  = visited[i];
        uint64_t us = unitary_sigma_uint64(x);

        /* Transition 1: x -> us - x (always > 0 because us > x for x>1) */
        uint64_t t1 = us - x;
        if (t1 > 0 && !contains(visited, sz, t1)) {
            if (sz == cap) {
                cap *= 2;
                uint64_t *tmp = (uint64_t *)realloc(visited, cap * sizeof(uint64_t));
                if (tmp == NULL) { free(visited); return (seq_t)sz; }
                visited = tmp;
            }
            visited[sz++] = t1;
        }

        /* Transition 2: x -> gcd(x, us) */
        uint64_t t2 = gcd_u64(x, us);
        if (t2 > 0 && !contains(visited, sz, t2)) {
            if (sz == cap) {
                cap *= 2;
                uint64_t *tmp = (uint64_t *)realloc(visited, cap * sizeof(uint64_t));
                if (tmp == NULL) { free(visited); return (seq_t)sz; }
                visited = tmp;
            }
            visited[sz++] = t2;
        }
    }

    free(visited);
    return (seq_t)sz;
}
