/*
 * A319826  GCD of the strict integer partition with FDH number n; GCD of the
 *          indices (in A050376) of Fermi-Dirac prime factors of n.
 * https://oeis.org/A319826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd of indices (in A050376) of the Fermi-Dirac prime
 *            factors of n; each p^e splits into p^(2^k) for each set bit k of
 *            e; a(1)=0. Computed by factoring plus a sieve
 * Range:     u8 n <= 1510, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t A319826_isqrt(uint64_t x) {
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > x) b >>= 2;
    while (b) {
        if (x >= r + b) { x -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

static uint64_t A319826_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* index of Fermi-Dirac prime q = number of FD primes <= q */
static uint64_t A319826_index(const unsigned char *comp, uint64_t q) {
    uint64_t total = 0, r = q;
    while (r >= 2) {
        uint64_t c = 0, i;
        for (i = 2; i <= r; i++) if (!comp[i]) c++;
        total += c;
        r = A319826_isqrt(r);
    }
    return total;
}

seq_t a(idx_t n) {
    if (n <= 1) return 0;
    uint64_t N = (uint64_t)n, i, j;
    unsigned char *comp = (unsigned char *)calloc((size_t)N + 1, 1);
    if (!comp) return 0;
    for (i = 2; i * i <= N; i++)
        if (!comp[i])
            for (j = i * i; j <= N; j += i) comp[j] = 1;
    uint64_t g = 0, m = N;
    for (uint64_t p = 2; p <= m; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        uint64_t q = p;
        while (e) {
            if (e & 1) g = A319826_gcd(g, A319826_index(comp, q));
            e >>= 1;
            if (e) q *= q;
        }
    }
    free(comp);
    return (seq_t)g;
}
