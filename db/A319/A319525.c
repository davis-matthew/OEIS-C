/*
 * A319525  Completely multiplicative with a(prime(k)) = prime(2*k - 1) (where
 *          prime(k) denotes the k-th prime).
 * https://oeis.org/A319525
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = Prod prime(2*pi(p) - 1)^e over p^e || n
 * Range:     u8 n <= 44, u16 n <= 1874, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* growing prime table: pr[0..npr-1] are the primes <= L, pi[x] = #primes <= x */
static uint32_t *pr = NULL, *pi = NULL;
static uint64_t npr = 0, L = 0;

static void grow(uint64_t want_L)
{
    uint64_t NL = L ? L : 1024;
    while (NL < want_L) NL *= 2;
    if (NL <= L) return;
    unsigned char *c = (unsigned char *)calloc(NL + 1, 1);
    free(pr); free(pi);
    pi = (uint32_t *)malloc((NL + 1) * sizeof(uint32_t));
    npr = 0;
    for (uint64_t i = 2; i <= NL; i++)
        if (!c[i]) { npr++; for (uint64_t j = i * i; j <= NL; j += i) c[j] = 1; }
    pr = (uint32_t *)malloc((npr + 1) * sizeof(uint32_t));
    npr = 0;
    pi[0] = pi[1] = 0;
    for (uint64_t i = 2; i <= NL; i++) {
        if (!c[i]) pr[npr++] = (uint32_t)i;
        pi[i] = (uint32_t)npr;
    }
    free(c);
    L = NL;
}

/* prime(k), k >= 1 */
static uint64_t prime_k(uint64_t k)
{
    while (npr < k) grow(2 * L + 2);
    return pr[k - 1];
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t r = 1;
    if (L < m) grow(m);
    for (uint64_t i = 0; m > 1; i++) {
        uint64_t p = pr[i];
        if (p * p > m) p = m;            /* remaining factor is prime */
        while (m % p == 0) {
            m /= p;
            r *= (seq_t)prime_k(2 * (uint64_t)pi[p] - 1);
        }
    }
    return r;
}
