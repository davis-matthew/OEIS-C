/*
 * A218120  G.f.: A(x) = exp( Sum_{n>=1} A069865(n)/2*x^n/n ) where A069865(n)
 *          = Sum_{k=0..n} C(n,k)^6.
 * https://oeis.org/A218120
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. A(x) = exp( Sum_{n>=1} A069865(n)/2*x^n/n ), A069865(n) =
 *            Sum_{k=0..n} C(n,k)^6; * computed via n*a(n) = Sum_{k=1..n}
 *            (A069865(k)/2)*a(n-k), a(0) = 1, * evaluated modulo several
 *            primes p ~ 2^31 and recombined exactly by CRT (Garner). * Since
 *            A069865(k)/2 <= 64^k/2, a(n) <= 64^n, so ceil((6n+...
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 7, u64 n <= 13, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   is_prime_u64, powmod_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/powmod_u64.h"
#include "../utils/is_prime_u64.h"

static uint64_t A218120_residue(idx_t n, uint64_t p, uint64_t *inv, uint64_t *h, uint64_t *r)
{
    idx_t i, k, j, m;
    inv[1] = 1;
    for (i = 2; i <= n + 1; ++i)
        inv[i] = (p - ((p / i) * inv[p % i]) % p) % p;
    uint64_t inv2 = inv[2 <= n + 1 ? 2 : 1];
    if (n + 1 < 2) inv2 = (p + 1) / 2;
    for (k = 1; k <= n; ++k) {
        uint64_t C = 1, sum = 0;
        for (j = 0; j <= k; ++j) {
            uint64_t c2 = C * C % p;
            uint64_t c3 = c2 * C % p;
            sum = (sum + c3 * c3 % p) % p;
            if (j < k)
                C = (C * ((k - j) % p)) % p * inv[j + 1] % p;
        }
        h[k] = sum * inv2 % p;
    }
    r[0] = 1;
    for (m = 1; m <= n; ++m) {
        uint64_t s = 0;
        for (k = 1; k <= m; ++k)
            s = (s + h[k] * r[m - k]) % p;
        r[m] = s * inv[m] % p;
    }
    return r[n];
}

seq_t a(idx_t n)
{
    size_t K = (size_t)((6 * n + 1) / 30) + 2;
    uint64_t *primes = (uint64_t *)malloc(K * sizeof(uint64_t));
    uint64_t *res = (uint64_t *)malloc(K * sizeof(uint64_t));
    uint64_t *coef = (uint64_t *)malloc(K * sizeof(uint64_t));
    uint64_t *inv = (uint64_t *)malloc(((size_t)n + 3) * sizeof(uint64_t));
    uint64_t *h = (uint64_t *)malloc(((size_t)n + 2) * sizeof(uint64_t));
    uint64_t *r = (uint64_t *)malloc(((size_t)n + 2) * sizeof(uint64_t));
    size_t i, j;

    uint64_t cand = (1ULL << 31) - 1;
    for (i = 0; i < K; ++i) {
        while (!is_prime_u64(cand)) cand -= 2;
        primes[i] = cand;
        cand -= 2;
    }
    for (i = 0; i < K; ++i)
        res[i] = A218120_residue(n, primes[i], inv, h, r);

    /* Garner mixed-radix coefficients */
    for (i = 0; i < K; ++i) {
        uint64_t p = primes[i];
        uint64_t t = res[i] % p;
        for (j = 0; j < i; ++j) {
            uint64_t cj = coef[j] % p;
            t = (t + p - cj) % p;
            t = t * powmod_u64(primes[j] % p, p - 2, p) % p;
        }
        coef[i] = t;
    }

    seq_t x = 0;
    seq_t P = 1;
    for (i = 0; i < K; ++i) {
        x += (seq_t)coef[i] * P;
        P *= (seq_t)primes[i];
    }

    free(primes); free(res); free(coef); free(inv); free(h); free(r);
    return x;
}
