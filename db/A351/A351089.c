/*
 * A351089  Number of iterations of map x -> A003415(x) needed to reach a
 *          number >= A276086(n), when starting from x = n, or -1 if such
 *          number is never reached.
 * https://oeis.org/A351089
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, base, look
 * Formula:   iterate x -> A003415(x) starting from x = n, counting steps
 *            until x >= A276086(n); a(n) = -1 if the orbit hits 0/1 or a
 *            fixed point (p^p) first. Uses 128-bit internal arithmetic with
 *            trial division + Pollard rho for factoring
 * Range:     i8 n <= 65537, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef unsigned __int128 u128_t;

static uint32_t *A351089_pr = NULL;
static size_t A351089_npr = 0;

static void A351089_init_primes(void) {
    if (A351089_pr) return;
    const uint32_t LIM = 65536;
    unsigned char *s = (unsigned char *)calloc(LIM + 1, 1);
    A351089_pr = (uint32_t *)malloc(sizeof(uint32_t) * 7000);
    for (uint32_t i = 2; i <= LIM; i++) {
        if (!s[i]) {
            A351089_pr[A351089_npr++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= LIM; j += i) s[j] = 1;
        }
    }
    free(s);
}

static u128_t A351089_addm(u128_t r, u128_t a, u128_t m) {
    return (r >= m - a) ? r - (m - a) : r + a;
}

static u128_t A351089_mulm(u128_t a, u128_t b, u128_t m) {
    if ((m >> 64) == 0) return (a * b) % m;
    if ((m >> 110) == 0) {
        u128_t r = 0;
        for (int i = 96; i >= 0; i -= 16) {
            r = (r << 16) % m;
            r = (r + a * ((b >> i) & 0xFFFF)) % m;
        }
        return r;
    }
    u128_t r = 0;
    a %= m;
    while (b) {
        if (b & 1) r = A351089_addm(r, a, m);
        a = A351089_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static u128_t A351089_powm(u128_t b, u128_t e, u128_t m) {
    u128_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A351089_mulm(r, b, m);
        b = A351089_mulm(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A351089_isprime(u128_t n) {
    static const uint32_t bases[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    if (n < 2) return false;
    for (int i = 0; i < 16; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    u128_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 16; i++) {
        u128_t x = A351089_powm(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A351089_mulm(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static u128_t A351089_gcd(u128_t a, u128_t b) {
    while (b) { u128_t t = a % b; a = b; b = t; }
    return a;
}

static u128_t A351089_rho(u128_t n) {
    for (u128_t c = 1;; c++) {
        u128_t y = 2, x = 2, q = 1, g = 1, ys = 2;
        uint64_t r = 1;
        const uint64_t mstep = 128;
        do {
            x = y;
            for (uint64_t i = 0; i < r; i++) y = A351089_addm(A351089_mulm(y, y, n), c, n);
            uint64_t k = 0;
            do {
                ys = y;
                uint64_t lim = (mstep < r - k) ? mstep : r - k;
                for (uint64_t i = 0; i < lim; i++) {
                    y = A351089_addm(A351089_mulm(y, y, n), c, n);
                    u128_t d = x > y ? x - y : y - x;
                    q = A351089_mulm(q, d, n);
                }
                g = A351089_gcd(q, n);
                k += mstep;
            } while (k < r && g == 1);
            r <<= 1;
        } while (g == 1);
        if (g == n) {
            do {
                ys = A351089_addm(A351089_mulm(ys, ys, n), c, n);
                u128_t d = x > ys ? x - ys : ys - x;
                g = A351089_gcd(d, n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}

/* collect prime factors (with multiplicity) of n, where n has no factor < 65536 */
static void A351089_factor_big(u128_t n, u128_t *out, int *cnt) {
    if (n == 1) return;
    if (A351089_isprime(n)) { out[(*cnt)++] = n; return; }
    u128_t d = A351089_rho(n);
    A351089_factor_big(d, out, cnt);
    A351089_factor_big(n / d, out, cnt);
}

static u128_t A351089_deriv(u128_t x) {
    if (x <= 1) return 0;
    u128_t res = 0, rem = x;
    for (size_t i = 0; i < A351089_npr; i++) {
        uint32_t p = A351089_pr[i];
        if ((u128_t)p * p > rem) break;
        while (rem % p == 0) { rem /= p; res += x / p; }
    }
    if (rem > 1) {
        u128_t big = (u128_t)65536 * 65536;
        if (rem < big) {
            res += x / rem;
        } else {
            u128_t fs[130];
            int cnt = 0;
            A351089_factor_big(rem, fs, &cnt);
            for (int i = 0; i < cnt; i++) res += x / fs[i];
        }
    }
    return res;
}

static u128_t A351089_A276086(idx_t n) {
    u128_t MAXV = ~(u128_t)0;
    u128_t t = 1;
    uint64_t rem = n;
    size_t i = 0;
    while (rem > 0 && i < A351089_npr) {
        uint64_t p = A351089_pr[i];
        uint64_t d = rem % p;
        rem /= p;
        for (uint64_t j = 0; j < d; j++) {
            if (t > MAXV / p) t = MAXV; else t *= p;
        }
        i++;
    }
    return t;
}

seq_t a(idx_t n) {
    A351089_init_primes();
    u128_t T = A351089_A276086(n);
    u128_t x = (u128_t)n;
    long k = 0;
    while (x < T) {
        if (x <= 1) return (seq_t)(-1);
        u128_t y = A351089_deriv(x);
        if (y == x) return (seq_t)(-1);
        x = y;
        k++;
        if (k > 100000) return (seq_t)(-1);
    }
    return (seq_t)k;
}
