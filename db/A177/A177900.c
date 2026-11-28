/*
 * A177900  Smallest positive integer k such that the sum of the proper
 *          divisors of k gives the n-th prime, or 0 if prime(n) belongs to
 *          A005114.
 * https://oeis.org/A177900
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with sigma(k) - k = prime(n); 0 for the untouchable
 *            primes 2 and 5
 * Range:     u8 n <= 16, u16 n <= 375, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* s(k) = sigma(k) - k.  For p = prime(n): if p - 1 = q + r with primes q < r
   then s(q*r) = p, so the answer is <= K0 = q*r with the least such q (the
   least product for a fixed sum); otherwise k <= (p-1)^2 since composite k has
   s(k) > sqrt(k) and prime k has s(k) = 1.  2 and 5 are untouchable (no k).
   A sieve of s(k) up to L >= K records the least k for every value <= L. */
static uint32_t *first = NULL;
static uint64_t L = 0;

static void build(uint64_t NL)
{
    uint64_t *s = (uint64_t *)calloc(NL + 1, sizeof(uint64_t));
    for (uint64_t d = 1; d <= NL / 2; d++)
        for (uint64_t j = 2 * d; j <= NL; j += d) s[j] += d;
    free(first);
    first = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    for (uint64_t k = 2; k <= NL; k++)
        if (s[k] <= NL && first[s[k]] == 0) first[s[k]] = (uint32_t)k;
    free(s);
    L = NL;
}

static int isprime(uint64_t x)
{
    if (x < 2) return 0;
    for (uint64_t d = 2; d * d <= x; d++) if (x % d == 0) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    static uint64_t *pr = NULL, np = 0, cap = 0, last = 1;
    while (np < (uint64_t)n) {                 /* primes in order, kept */
        do last++; while (!isprime(last));
        if (np == cap) { cap = cap ? 2 * cap : 1024; pr = (uint64_t *)realloc(pr, cap * sizeof(uint64_t)); }
        pr[np++] = last;
    }
    uint64_t p = pr[n - 1], K = 0;
    if (p == 2 || p == 5) return 0;
    for (uint64_t q = 2; 2 * q < p - 1; q++)
        if (isprime(q) && isprime(p - 1 - q)) { K = q * (p - 1 - q); break; }
    if (!K) K = (p - 1) * (p - 1);
    if (K > L) build(K < 2 * L ? 2 * L : K);
    return (seq_t)first[p];
}
