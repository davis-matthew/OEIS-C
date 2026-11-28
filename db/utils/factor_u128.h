/* factor_u128: primality and complete factorisation of 128-bit unsigned
 * integers (trial division by primes < 2^10, Miller-Rabin to the first 16
 * prime bases -- deterministic below 3.3e24, no counterexample known below
 * 2^128 -- and Brent's Pollard rho).
 * Shared helper of the OEIS-C database (db/utils). */
#ifndef OEISC_UTILS_FACTOR_U128_H
#define OEISC_UTILS_FACTOR_U128_H
#include <stdint.h>

typedef unsigned __int128 fu128;

static fu128 fu128_mulmod(fu128 x, fu128 y, fu128 m)       /* x*y mod m, any m < 2^128 */
{
    if (m >> 64 == 0) return (x % m) * (y % m) % m;
    fu128 r = 0;
    x %= m; y %= m;
    while (y) {
        if (y & 1) r = (r >= m - x) ? r - (m - x) : r + x;
        x = (x >= m - x) ? x - (m - x) : x + x;
        y >>= 1;
    }
    return r;
}

/* Miller-Rabin to the first 16 prime bases: deterministic below 3.3e24, no
   counterexample known below 2^128 */
static int fu128_isprime(fu128 c)
{
    static const unsigned P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    if (c < 2) return 0;
    for (int i = 0; i < 16; i++) {
        if (c == P[i]) return 1;
        if (c % P[i] == 0) return 0;
    }
    fu128 d = c - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 16; i++) {
        fu128 x = 1, b = P[i], e = d;
        while (e) { if (e & 1) x = fu128_mulmod(x, b, c); b = fu128_mulmod(b, b, c); e >>= 1; }
        if (x == 1 || x == c - 1) continue;
        int comp = 1;
        for (int r = 1; r < s && comp; r++) { x = fu128_mulmod(x, x, c); if (x == c - 1) comp = 0; }
        if (comp) return 0;
    }
    return 1;
}

static fu128 fu128_gcd(fu128 x, fu128 y) { while (y) { fu128 t = x % y; x = y; y = t; } return x; }

/* a nontrivial factor of an odd composite m (Brent's rho, c = 1, 2, ...) */
static fu128 fu128_rho(fu128 m)
{
    for (fu128 c = 1;; c++) {
        fu128 y = 2, x = 2, q = 1, g = 1, ys = 2;
        uint64_t r = 1, k, i;
        do {
            x = y;
            for (i = 0; i < r; i++) y = (fu128_mulmod(y, y, m) + c) % m;
            for (k = 0; k < r && g == 1; k += 128) {
                ys = y;
                for (i = 0; i < 128 && i < r - k; i++) {
                    y = (fu128_mulmod(y, y, m) + c) % m;
                    q = fu128_mulmod(q, x > y ? x - y : y - x, m);
                }
                g = fu128_gcd(q, m);
            }
            r *= 2;
        } while (g == 1);
        if (g == m)
            do { ys = (fu128_mulmod(ys, ys, m) + c) % m; g = fu128_gcd(x > ys ? x - ys : ys - x, m); } while (g == 1);
        if (g != m) return g;
    }
}

static void fu128_split(fu128 m, fu128 *pr, int *c)
{
    if (m == 1) return;
    if (fu128_isprime(m)) { pr[(*c)++] = m; return; }
    fu128 d = fu128_rho(m);
    fu128_split(d, pr, c);
    fu128_split(m / d, pr, c);
}

/* m >= 1: distinct primes pr[0..k-1] (ascending) with exponents ex[]; returns k (<= 40) */
static int factor_u128(fu128 m, fu128 *pr, int *ex)
{
    fu128 raw[130];
    int c = 0, k = 0;
    for (unsigned p = 2; p < 1024 && m > 1; p += (p == 2 ? 1 : 2))
        while (m % p == 0) { raw[c++] = p; m /= p; }
    fu128_split(m, raw, &c);
    for (int i = 1; i < c; i++) {            /* insertion sort */
        fu128 v = raw[i];
        int j = i - 1;
        while (j >= 0 && raw[j] > v) { raw[j + 1] = raw[j]; j--; }
        raw[j + 1] = v;
    }
    for (int i = 0; i < c; i++) {
        if (k && pr[k - 1] == raw[i]) ex[k - 1]++;
        else { pr[k] = raw[i]; ex[k] = 1; k++; }
    }
    return k;
}

#endif
