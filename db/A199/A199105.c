/*
 * A199105  Numbers k such that lambda(k) < A011773(k) < phi(k), where lambda
 *          is the Carmichael reduced totient function and phi the Euler
 *          totient function.
 * https://oeis.org/A199105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with lambda(k) < A011773(k) < phi(k); found by a
 *            incremental search over k with factorization
 * Range:     u8 n <= 20, u16 n <= 4822, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A199105_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static int A199105_ok(uint64_t k) {
    uint64_t m = k, lam = 1, psi = 1, phi = 1;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            uint64_t pe1 = 1;
            while (m % p == 0) {
                m /= p;
                e++;
                if (e > 1) pe1 *= p;
            }
            uint64_t t = (p - 1) * pe1;
            uint64_t l = t;
            if (p == 2) {
                if (e > 2) l = (uint64_t)1 << (e - 2);
            }
            lam = lam / A199105_gcd(lam, l) * l;
            psi = psi / A199105_gcd(psi, t) * t;
            phi *= t;
        }
    }
    if (m > 1) {
        uint64_t t = m - 1;
        lam = lam / A199105_gcd(lam, t) * t;
        psi = psi / A199105_gcd(psi, t) * t;
        phi *= t;
    }
    return lam < psi && psi < phi;
}

seq_t a(idx_t n) {
    static uint64_t last_n = 0, last_k = 0;
    uint64_t cnt, k;
    if (last_n != 0 && (uint64_t)n >= last_n) {
        cnt = last_n;
        k = last_k;
    } else {
        cnt = 0;
        k = 0;
    }
    while (cnt < (uint64_t)n) {
        k++;
        if (A199105_ok(k)) cnt++;
    }
    last_n = cnt;
    last_k = k;
    return (seq_t)k;
}
