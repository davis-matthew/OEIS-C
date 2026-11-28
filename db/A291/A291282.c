/*
 * A291282  Primes p such that p does not divide any term of the Apery-like
 *          sequence A002895.
 * https://oeis.org/A291282
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that p does not divide any Domb number
 *            A002895(k). Uses the Lucas congruence for A002895, so only k < p
 *            matter. Those are computed mod p with n^3*d(n) =
 *            2*(2n-1)*(5n^2-5n+2)*d(n-1) - 64*(n-1)^3*d(n-2), d(0)=1, d(1)=4
 * Range:     u8 n <= 36, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool a291282_divides_some(uint64_t p) {
    if (p == 2) return true;
    uint32_t *inv = (uint32_t *)malloc((size_t)p * sizeof(uint32_t));
    uint64_t i, n;
    bool found = false;
    if (!inv) return false;
    inv[0] = 0;
    inv[1] = 1;
    for (i = 2; i < p; i++)
        inv[i] = (uint32_t)((p - (p / i) * inv[p % i] % p) % p);
    uint64_t d2 = 1, d1 = 4 % p;
    if (d1 == 0) found = true;
    for (n = 2; n < p && !found; n++) {
        uint64_t nm = n % p;
        uint64_t t1 = 2 * ((2 * nm - 1) % p) % p;
        t1 = t1 * ((5 * nm % p * nm % p + p * 5 - 5 * nm % p + 2) % p) % p;
        t1 = t1 * d1 % p;
        uint64_t q = (n - 1) % p;
        uint64_t t2 = 64 % p * (q * q % p * q % p) % p * d2 % p;
        uint64_t iv = inv[n];
        uint64_t iv3 = iv * iv % p * iv % p;
        uint64_t cur = (t1 + p - t2) % p * iv3 % p;
        if (cur == 0) found = true;
        d2 = d1;
        d1 = cur;
    }
    free(inv);
    return found;
}

static bool a291282_is_prime(uint64_t x) {
    uint64_t d;
    if (x < 2) return false;
    for (d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    static uint64_t terms[200000];
    static size_t cnt = 0;
    static uint64_t cand = 1;
    while (cnt < (size_t)n && cnt < 200000) {
        cand++;
        if (!a291282_is_prime(cand)) continue;
        if (!a291282_divides_some(cand)) terms[cnt++] = cand;
    }
    return (seq_t)terms[(size_t)n - 1];
}
