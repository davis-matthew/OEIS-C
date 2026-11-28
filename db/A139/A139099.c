/*
 * A139099  Numbers 2n+1 for which A002326(n) are record values of A002326.
 * https://oeis.org/A139099
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(k) = k-th odd number m=2n+1 whose multiplicative order of 2
 *            mod m (A002326(n)) exceeds all earlier orders; found by
 *            incremental search with order computed via the Carmichael
 *            function
 * Range:     u8 n <= 28, u16 n <= 2448, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A139099_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t A139099_pm(uint64_t b, uint64_t e, uint64_t m) {
    unsigned __int128 r = 1 % m, x = b % m;
    while (e) {
        if (e & 1) r = (r * x) % m;
        x = (x * x) % m;
        e >>= 1;
    }
    return (uint64_t)r;
}

static uint64_t A139099_order2(uint64_t m) {
    if (m == 1) return 1;
    uint64_t lam = 1, x = m;
    for (uint64_t p = 3; p * p <= x; p += 2) {
        if (x % p == 0) {
            uint64_t l = p - 1;
            x /= p;
            while (x % p == 0) { x /= p; l *= p; }
            lam = lam / A139099_gcd(lam, l) * l;
        }
    }
    if (x > 1) {
        uint64_t l = x - 1;
        lam = lam / A139099_gcd(lam, l) * l;
    }
    uint64_t t = lam, y = lam;
    for (uint64_t q = 2; q * q <= y; q++) {
        if (y % q == 0) {
            while (y % q == 0) y /= q;
            while (t % q == 0 && A139099_pm(2, t / q, m) == 1) t /= q;
        }
    }
    if (y > 1) {
        uint64_t q = y;
        while (t % q == 0 && A139099_pm(2, t / q, m) == 1) t /= q;
    }
    return t;
}

static uint64_t *A139099_terms = 0;
static size_t A139099_cnt = 0, A139099_cap = 0;
static uint64_t A139099_next = 1, A139099_rec = 0;

seq_t a(idx_t n) {
    while (A139099_cnt < (size_t)n) {
        uint64_t m = A139099_next;
        A139099_next += 2;
        if (m != 1 && m - 1 <= A139099_rec) continue;
        uint64_t o = A139099_order2(m);
        if (o > A139099_rec) {
            A139099_rec = o;
            if (A139099_cnt == A139099_cap) {
                A139099_cap = A139099_cap ? A139099_cap * 2 : 1024;
                A139099_terms = (uint64_t *)realloc(A139099_terms, A139099_cap * sizeof(uint64_t));
            }
            A139099_terms[A139099_cnt++] = m;
        }
    }
    return (seq_t)A139099_terms[(size_t)n - 1];
}
