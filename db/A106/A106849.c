/*
 * A106849  Values of n for which A106848(n) = n-1.
 * https://oeis.org/A106849
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(1) = 2; for n >= 2, a(n) = A001913(n), the n-th full reptend
 *            prime (primes p with 10 a primitive root mod p). Found by search
 * Range:     u8 n <= 20, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A106849_is_prime(uint64_t n) {
    if (n < 2) return false;
    if (n < 4) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (uint64_t i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

static uint64_t A106849_powmod(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (uint64_t)(((unsigned __int128)result * base) % mod);
        base = (uint64_t)(((unsigned __int128)base * base) % mod);
        exp >>= 1;
    }
    return result;
}

static bool A106849_full_reptend(uint64_t p) {
    if (p == 2 || p == 5) return false;
    uint64_t phi = p - 1;
    uint64_t temp = phi;
    for (uint64_t q = 2; q * q <= temp; q++) {
        if (temp % q == 0) {
            if (A106849_powmod(10, phi / q, p) == 1) return false;
            while (temp % q == 0) temp /= q;
        }
    }
    if (temp > 1) {
        if (A106849_powmod(10, phi / temp, p) == 1) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    if (n == 1) return (seq_t)2;
    idx_t count = 0;
    uint64_t p = 3;
    for (;; p += 2) {
        if (A106849_is_prime(p) && A106849_full_reptend(p)) {
            count++;
            if (count == n) return (seq_t)p;
        }
    }
}
