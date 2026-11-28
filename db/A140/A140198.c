/*
 * A140198  A002326((k-1)/2) for composite numbers k from A141229.
 * https://oeis.org/A140198
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (p-1)*p^2 where p is the n-th odd prime having 2 as a
 *            primitive root (A001122); i.e. the order of 2 mod p^3, found by
 *            a search over primes
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A140198_isprime(uint64_t x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A140198_pm(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

static bool A140198_two_prim(uint64_t p) {
    uint64_t m = p - 1, t = m;
    for (uint64_t q = 2; q * q <= t; q++) {
        if (t % q == 0) {
            while (t % q == 0) t /= q;
            if (A140198_pm(2, m / q, p) == 1) return false;
        }
    }
    if (t > 1 && A140198_pm(2, m / t, p) == 1) return false;
    return true;
}

seq_t a(idx_t n) {
    static uint64_t *found = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t cand = 3;
    while (cnt < (size_t)n) {
        if (A140198_isprime(cand) && A140198_two_prim(cand)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
            }
            found[cnt++] = cand;
        }
        cand += 2;
    }
    uint64_t p = found[n - 1];
    return (seq_t)(p - 1) * (seq_t)p * (seq_t)p;
}
