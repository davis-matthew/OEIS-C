/*
 * A309587  Primes p with 2 zeros in a fundamental period of A006190 mod p.
 * https://oeis.org/A309587
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that the zeros-per-period of A006190
 *            mod p is 2, i.e. A006190(z+1) == -1 (mod p) where z is the rank
 *            of apparition; found by search over primes
 * Range:     u8 n <= 17, u16 n <= 1200, u32 n <= 1200, u64 n <= 1200,
 *            u128 n <= 1200, big any n
 * Validated: full, pass, 1200 terms through n = 1200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A309587_isprime(uint64_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

static bool A309587_ok(uint64_t p) {
    uint64_t x0 = 0, x1 = 1;
    /* find smallest k>=1 with A006190(k) == 0 mod p; then x1 = A006190(k+1) */
    for (;;) {
        uint64_t x2 = (3 * x1 + x0) % p;
        x0 = x1;
        x1 = x2;
        if (x0 == 0) break;
    }
    return x1 == p - 1 && p > 2;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    uint64_t p = 1;
    while (count < n) {
        p++;
        if (A309587_isprime(p) && A309587_ok(p)) count++;
    }
    return (seq_t)p;
}
