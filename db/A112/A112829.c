/*
 * A112829  a(n) is 2n divided by A112828(n).
 * https://oeis.org/A112829
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*n/A051626(A002445(n)); A002445(n) is the product of
 *            primes p with (p-1) | 2n, so the period is lcm of ord_p(10) over
 *            those p other than 2 and 5
 * Range:     u8 n <= 132, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A112829_isprime(uint64_t p) {
    if (p < 2) return false;
    if (p % 2 == 0) return p == 2;
    for (uint64_t i = 3; i * i <= p; i += 2)
        if (p % i == 0) return false;
    return true;
}

static uint64_t A112829_powmod(uint64_t b, uint64_t e, uint64_t m) {
    unsigned __int128 r = 1, x = b % m;
    while (e) {
        if (e & 1) r = (r * x) % m;
        x = (x * x) % m;
        e >>= 1;
    }
    return (uint64_t)r;
}

static uint64_t A112829_ord10(uint64_t p) {
    uint64_t k = p - 1, t = p - 1;
    for (uint64_t q = 2; q * q <= t; q++) {
        if (t % q == 0) {
            while (t % q == 0) t /= q;
            while (k % q == 0 && A112829_powmod(10, k / q, p) == 1) k /= q;
        }
    }
    if (t > 1) {
        if (k % t == 0 && A112829_powmod(10, k / t, p) == 1) k /= t;
    }
    return k;
}

static uint64_t A112829_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n) {
    uint64_t two_n = 2 * (uint64_t)n;
    uint64_t L = 1;
    for (uint64_t d = 1; d * d <= two_n; d++) {
        if (two_n % d != 0) continue;
        uint64_t ds[2];
        int c = 0;
        ds[c++] = d;
        if (d * d != two_n) ds[c++] = two_n / d;
        for (int i = 0; i < c; i++) {
            uint64_t p = ds[i] + 1;
            if (p == 2 || p == 5) continue;
            if (!A112829_isprime(p)) continue;
            uint64_t o = A112829_ord10(p);
            L = L / A112829_gcd(L, o) * o;
        }
    }
    return (seq_t)(two_n / L);
}
