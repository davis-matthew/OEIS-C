/*
 * A336943  Least prime factor of 44745755^4 + 2^(4n+2).
 * https://oeis.org/A336943
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   N = x^4 + 4y^4 with x = 44745755, y = 2^n; N = A*B (Sophie Germain),
 *            A, B = x^2 + 2y^2 +- 2xy; a(n) = least prime factor of N
 * Range:     u8 none, u16 n <= 20, u32 n <= 56, u64 n <= 336, u128 n <= 336,
 *            big n <= 336
 * Validated: full, timeout, 337 terms through n = 336 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef unsigned __int128 u128;

static u128 m128(u128 x, u128 y, u128 m)       /* x*y mod m, any m < 2^128 */
{
    if (m >> 64 == 0) return (x % m) * (y % m) % m;
    u128 r = 0;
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
static int isprime128(u128 c)
{
    static const unsigned P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    if (c < 2) return 0;
    for (int i = 0; i < 16; i++) {
        if (c == P[i]) return 1;
        if (c % P[i] == 0) return 0;
    }
    u128 d = c - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 16; i++) {
        u128 x = 1, b = P[i], e = d;
        while (e) { if (e & 1) x = m128(x, b, c); b = m128(b, b, c); e >>= 1; }
        if (x == 1 || x == c - 1) continue;
        int comp = 1;
        for (int r = 1; r < s && comp; r++) { x = m128(x, x, c); if (x == c - 1) comp = 0; }
        if (comp) return 0;
    }
    return 1;
}

static u128 g128(u128 x, u128 y) { while (y) { u128 t = x % y; x = y; y = t; } return x; }

/* a nontrivial factor of composite odd m (Brent's rho, c = 1, 2, ...) */
static u128 rho(u128 m)
{
    for (u128 c = 1;; c++) {
        u128 y = 2, x, q = 1, g = 1, ys = 2;
        uint64_t r = 1, k, i;
        do {
            x = y;
            for (i = 0; i < r; i++) y = (m128(y, y, m) + c) % m;
            for (k = 0; k < r && g == 1; k += 128) {
                ys = y;
                for (i = 0; i < 128 && i < r - k; i++) {
                    y = (m128(y, y, m) + c) % m;
                    q = m128(q, x > y ? x - y : y - x, m);
                }
                g = g128(q, m);
            }
            r *= 2;
        } while (g == 1);
        if (g == m) {
            do { ys = (m128(ys, ys, m) + c) % m; g = g128(x > ys ? x - ys : ys - x, m); } while (g == 1);
        }
        if (g != m) return g;
    }
}

/* least prime factor of m >= 2 with no prime factor < 2^20 left */
static u128 lpf_big(u128 m)
{
    if (isprime128(m)) return m;
    u128 d = rho(m), a = lpf_big(d), b = lpf_big(m / d);
    return a < b ? a : b;
}

static uint64_t pw(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) { if (e & 1) r = (unsigned __int128)r * b % m; b = (unsigned __int128)b * b % m; e >>= 1; }
    return r;
}

/* Exact: primes p are tried in increasing order (segmented sieve, no bound),
   testing x^4 + 4*16^n == 0 (mod p).  For n <= 61 the factors A, B are below
   2^127, so after the primes below 2^20 they are factored completely (rho +
   Miller-Rabin) and the least prime factor is read off directly. */
seq_t a(idx_t n)
{
    const uint64_t X = 44745755;
    enum { SEG = 1 << 20 };
    static uint32_t *small = NULL;
    static size_t ns = 0;
    if (!small) {                                   /* primes below 2^16 for the sieve */
        unsigned char *c = (unsigned char *)calloc(1 << 16, 1);
        small = (uint32_t *)malloc(sizeof(uint32_t) * 7000);
        for (uint32_t i = 2; i < (1u << 16); i++)
            if (!c[i]) { small[ns++] = i; for (uint32_t j = i * i; j < (1u << 16); j += i) c[j] = 1; }
        free(c);
    }
    unsigned char *seg = (unsigned char *)malloc(SEG);
    for (uint64_t lo = 0;; lo += SEG) {
        if (lo == SEG && (uint64_t)n <= 61) {       /* primes < 2^20 done: factor A and B */
            u128 y2 = (u128)1 << (2 * n), xx = (u128)X * X, xy = ((u128)X << n);
            u128 A = xx + 2 * y2 + 2 * xy, B = xx + 2 * y2 - 2 * xy;
            free(seg);
            u128 la = lpf_big(A), lb = lpf_big(B);
            return (seq_t)(la < lb ? la : lb);
        }
        for (uint64_t i = 0; i < SEG; i++) seg[i] = 1;
        for (size_t k = 0; k < ns; k++) {
            uint64_t p = small[k];
            if (p * p >= lo + SEG) break;
            uint64_t st = lo > p * p ? (lo + p - 1) / p * p : p * p;
            for (uint64_t j = st; j < lo + SEG; j += p) seg[j - lo] = 0;
        }
        for (uint64_t i = (lo ? 0 : 2); i < SEG; i++) {
            if (!seg[i]) continue;
            uint64_t p = lo + i;
            if ((pw(X, 4, p) + 4 * pw(16, (uint64_t)n, p)) % p == 0) { free(seg); return (seq_t)p; }
        }
    }
}
