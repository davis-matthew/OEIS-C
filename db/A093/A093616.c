/*
 * A093616  a(n) is the smallest k such that k*n has exactly as many divisors
 *          as n^2.
 * https://oeis.org/A093616
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k >= 1 with d(k n) = d(n^2) = prod (2e+1); k <= n, so
 *            k is searched from 1 using the factorisations of n and k
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* a(n) = least k with d(k n) = d(n^2); k = n always works, so k runs from 1
   to n, and d(k n) comes from the factorisations of n and k (smallest prime
   factor sieve up to n). (The old code only tried k built from n's own
   primes, missing, e.g., a(144) = 25.) */
static uint32_t *A093616_spf = NULL;
static uint64_t A093616_lim = 0;

static void A093616_sieve(uint64_t L)
{
    uint64_t i, j;
    if (L <= A093616_lim) return;
    free(A093616_spf);
    A093616_spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    if (!A093616_spf) exit(EXIT_FAILURE);
    for (i = 2; i <= L; i++)
        if (!A093616_spf[i])
            for (j = i; j <= L; j += i)
                if (!A093616_spf[j]) A093616_spf[j] = (uint32_t)i;
    A093616_lim = L;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, x, k, T = 1;
    uint64_t P[64], E[64];
    int np = 0, i;
    if (N < 1) return (seq_t)0;
    A093616_sieve(N < 16 ? 16 : N);
    for (x = N; x > 1; ) {                     /* n = prod P^E */
        uint64_t q = A093616_spf[x];
        P[np] = q; E[np] = 0;
        while (x % q == 0) { x /= q; E[np]++; }
        T *= 2 * E[np] + 1;
        np++;
    }
    for (k = 1; k <= N; k++) {
        uint64_t F[64], d = 1;
        for (i = 0; i < np; i++) F[i] = E[i];
        for (x = k; x > 1; ) {
            uint64_t q = A093616_spf[x], c = 0;
            while (x % q == 0) { x /= q; c++; }
            for (i = 0; i < np && P[i] != q; i++) ;
            if (i < np) F[i] += c; else d *= c + 1;
        }
        for (i = 0; i < np; i++) d *= F[i] + 1;
        if (d == T) return (seq_t)k;
    }
    return (seq_t)N;
}
