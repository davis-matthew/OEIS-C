/*
 * A349633  Numerators of the Möbius transform of ratio A003961(n)/n.
 * https://oeis.org/A349633
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of Sum_{d|n} mu(n/d)*A003961(d)/d;
 *            multiplicative, g(p^e) = q^(e-1)*(q-p)/p^e with q =
 *            nextprime(p), reduced across primes
 * Range:     u8 n <= 127, u16 n <= 4095, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint64_t A349633_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static void A349633_mul(seq_t *num, uint64_t *den, uint64_t x) {
    uint64_t g = A349633_gcd(x, *den);
    *den /= g;
    *num *= (seq_t)(x / g);
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    uint64_t den = m;
    uint64_t ps[20], es[20];
    int cnt = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            ps[cnt] = p; es[cnt] = e; cnt++;
        }
    }
    if (m > 1) { ps[cnt] = m; es[cnt] = 1; cnt++; }
    seq_t num = 1;
    for (int i = 0; i < cnt; i++) {
        uint64_t p = ps[i];
        uint64_t q = next_prime(p);
        A349633_mul(&num, &den, q - p);
        for (uint64_t k = 1; k < es[i]; k++) A349633_mul(&num, &den, q);
    }
    return num;
}
