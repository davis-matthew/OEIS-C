/*
 * A285058  Numbers k such that k = A104714(A285057(k)).
 * https://oeis.org/A285058
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with k = A104714(A285057(k)), i.e. gcd(F(M),
 *            M) = k where M = lcm(k, A001177(k)); found by increasing search,
 *            A001177 via factorization and the rank of apparition
 * Range:     u8 n <= 85, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef unsigned __int128 A285058_u128;

static uint64_t A285058_fibmod(uint64_t n, uint64_t m) {
    if (m == 1) return 0;
    uint64_t a = 0, b = 1 % m;
    int top = 63;
    while (top >= 0 && !((n >> top) & 1)) top--;
    for (int i = top; i >= 0; i--) {
        uint64_t t = (2 * b) % m;
        t = (t + m - a) % m;
        uint64_t c = (uint64_t)((A285058_u128)a * t % m);
        uint64_t d = (uint64_t)(((A285058_u128)a * a % m + (A285058_u128)b * b % m) % m);
        if ((n >> i) & 1) {
            a = d;
            b = (c + d) % m;
        } else {
            a = c;
            b = d;
        }
    }
    return a;
}

static uint64_t A285058_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

/* rank of apparition of prime p */
static uint64_t A285058_zprime(uint64_t p) {
    if (p == 2) return 3;
    if (p == 5) return 5;
    uint64_t r = p % 5;
    uint64_t N = (r == 1 || r == 4) ? p - 1 : p + 1;
    uint64_t d = N, x = N;
    for (uint64_t q = 2; q * q <= x; q++) {
        if (x % q == 0) {
            while (x % q == 0) x /= q;
            while (d % q == 0 && A285058_fibmod(d / q, p) == 0) d /= q;
        }
    }
    if (x > 1) {
        uint64_t q = x;
        if (d % q == 0 && A285058_fibmod(d / q, p) == 0) d /= q;
    }
    return d;
}

static uint64_t A285058_z(uint64_t k) {
    uint64_t z = 1, x = k;
    for (uint64_t p = 2; p * p <= x || x > 1; p++) {
        uint64_t q = p;
        if (p * p > x) q = x;
        if (x % q != 0) continue;
        int e = 0;
        while (x % q == 0) { x /= q; e++; }
        uint64_t d = A285058_zprime(q);
        uint64_t pe = q;
        for (int i = 2; i <= e; i++) {
            pe *= q;
            if (A285058_fibmod(d, pe) != 0) d *= q;
        }
        z = z / A285058_gcd(z, d) * d;
        if (p * p > x && x == 1) break;
        if (q == x + 0 && x == 1) break;
    }
    return z;
}

static uint64_t *A285058_list = 0;
static uint64_t A285058_cnt = 0, A285058_cap = 0, A285058_k = 0;

seq_t a(idx_t n) {
    while (A285058_cnt < (uint64_t)n) {
        uint64_t k = ++A285058_k;
        uint64_t z = A285058_z(k);
        uint64_t M = k / A285058_gcd(k, z) * z;
        uint64_t f = A285058_fibmod(M, M);
        uint64_t g = A285058_gcd(M, f);
        if (g == k) {
            if (A285058_cnt == A285058_cap) {
                A285058_cap = A285058_cap ? A285058_cap * 2 : 1024;
                A285058_list = (uint64_t *)realloc(A285058_list, A285058_cap * sizeof(uint64_t));
            }
            A285058_list[A285058_cnt++] = k;
        }
    }
    return (seq_t)A285058_list[n - 1];
}
