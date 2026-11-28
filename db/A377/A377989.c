/*
 * A377989  Numbers k such that A003415(A276085(k)) has no p^p-factors, where
 *          A003415 is the arithmetic derivative, and A276085 is fully
 *          additive with a(p) = p#/p.
 * https://oeis.org/A377989
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that A003415(A276085(k)) > 0 and no
 *            prime p has p^p dividing it; A276085 is fully additive with a(p)
 *            = (product of primes < p), and the arithmetic derivative is
 *            computed by trial division plus Pollard rho (search over k)
 * Range:     u8 n <= 22, u16 n <= 30, u32 n <= 47, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static seq_t sd_addm(seq_t x, seq_t y, seq_t m) {
    return (x >= m - y) ? (seq_t)(x - (m - y)) : (seq_t)(x + y);
}

static seq_t sd_mulm(seq_t a, seq_t b, seq_t m) {
    seq_t r = 0;
    a = a % m;
    while (b > 0) {
        if ((b & 1) != 0) r = sd_addm(r, a, m);
        a = sd_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t sd_powm(seq_t a, seq_t e, seq_t m) {
    seq_t r = 1 % m;
    a = a % m;
    while (e > 0) {
        if ((e & 1) != 0) r = sd_mulm(r, a, m);
        a = sd_mulm(a, a, m);
        e >>= 1;
    }
    return r;
}

static bool sd_isprime(seq_t n) {
    if (n < 2) return false;
    static const int bases[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    for (int i = 0; i < 16; i++) {
        seq_t b = (seq_t)bases[i];
        if ((long long)b != bases[i]) break;
        if (n == b) return true;
        if (n % b == 0) return false;
    }
    seq_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 16; i++) {
        seq_t b = (seq_t)bases[i];
        if ((long long)b != bases[i]) break;
        seq_t x = sd_powm(b, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = sd_mulm(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static seq_t sd_gcd(seq_t a, seq_t b) {
    while (b != 0) { seq_t t = a % b; a = b; b = t; }
    return a;
}

/* returns a nontrivial factor of composite odd n, or 0 on failure */
static seq_t sd_rho(seq_t n) {
    if (n % 2 == 0) return 2;
    for (int c = 1; c < 200; c++) {
        seq_t cc = (seq_t)c % n;
        seq_t x = 2, y = 2, d = 1;
        long long it = 0;
        while (d == 1 && it < (1LL << 24)) {
            x = sd_addm(sd_mulm(x, x, n), cc, n);
            y = sd_addm(sd_mulm(y, y, n), cc, n);
            y = sd_addm(sd_mulm(y, y, n), cc, n);
            seq_t diff = (x > y) ? (seq_t)(x - y) : (seq_t)(y - x);
            d = sd_gcd(diff, n);
            it++;
        }
        if (d != 1 && d != n) return d;
    }
    return 0;
}

/* sum over prime factors p (with multiplicity) of r of mtot / p */
static seq_t sd_rec(seq_t mtot, seq_t r) {
    if (r < 2) return 0;
    if (sd_isprime(r)) return mtot / r;
    seq_t f = sd_rho(r);
    if (f == 0 || f == 1 || f == r) return mtot / r; /* give up: treat as prime */
    return sd_rec(mtot, f) + sd_rec(mtot, r / f);
}

static seq_t sd_deriv(seq_t m) {
    if (m < 2) return 0;
    seq_t r = m, res = 0;
    bool done = false;
    for (int d = 2; d <= 1000; d++) {
        seq_t sd = (seq_t)d;
        if ((long long)sd != d) break;
        if (r / sd < sd) { done = true; break; }
        while (r % sd == 0) { res += m / sd; r /= sd; }
    }
    if (r > 1) {
        if (done) res += m / r;
        else res += sd_rec(m, r);
    }
    return res;
}

static bool sd_smallprime(uint64_t n) {
    if (n < 2) return false;
    for (uint64_t d = 2; d * d <= n; d++) if (n % d == 0) return false;
    return true;
}

static bool sd_good(uint64_t k) {
    /* m = A276085(k) */
    seq_t m = 0;
    uint64_t r = k;
    for (uint64_t p = 2; p * p <= r; p++) {
        if (r % p == 0) {
            int e = 0;
            while (r % p == 0) { r /= p; e++; }
            seq_t prod = 1;
            for (uint64_t q = 2; q < p; q++) if (sd_smallprime(q)) prod = prod * (seq_t)q;
            m += (seq_t)e * prod;
        }
    }
    if (r > 1) {
        seq_t prod = 1;
        for (uint64_t q = 2; q < r; q++) if (sd_smallprime(q)) prod = prod * (seq_t)q;
        m += prod;
    }
    seq_t d = sd_deriv(m);
    if (d == 0) return false;
    for (uint64_t p = 2; p < 200; p++) {
        if (!sd_smallprime(p)) continue;
        seq_t sp = (seq_t)p;
        seq_t pw = 1;
        bool ok = true;
        for (uint64_t i = 0; i < p; i++) {
            if (pw > d / sp) { ok = false; break; }
            pw *= sp;
        }
        if (!ok) break;
        if (d % pw == 0) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t nextk = 1;
    while (cnt < (size_t)n) {
        uint64_t k = nextk++;
        if (sd_good(k)) {
            if (cnt >= cap) {
                cap = cap ? cap * 2 : 64;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[cnt++] = k;
        }
    }
    return (seq_t)terms[(size_t)n - 1];
}
