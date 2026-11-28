/*
 * A103338  Largest primitive root of numbers in sequence A103336.
 * https://oeis.org/A103338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = largest primitive root (A046146) of A103336(n); computed
 *            by scanning m = 1, 2, 3, ... and keeping the largest primitive
 *            root of each m whose largest primitive root is not prime
 * Range:     u8 n <= 68, u16 n <= 9024, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static uint64_t A103338_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A103338_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A103338_mulmod(r, b, m);
        b = A103338_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static uint64_t A103338_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* distinct prime factors */
static int A103338_pf(uint64_t n, uint64_t *pf)
{
    int c = 0;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            pf[c++] = p;
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) pf[c++] = n;
    return c;
}

static bool A103338_isprime(uint64_t n)
{
    if (n < 2) return false;
    for (uint64_t p = 2; p * p <= n; ++p)
        if (n % p == 0) return false;
    return true;
}

static bool A103338_cyclic(uint64_t n)
{
    if (n == 1 || n == 2 || n == 4) return true;
    uint64_t m = n;
    if ((m & 1) == 0) {
        m >>= 1;
        if ((m & 1) == 0) return false;
    }
    uint64_t pf[24];
    return A103338_pf(m, pf) == 1;
}

/* largest primitive root of n (n>=3, cyclic) */
static uint64_t A103338_lpr(uint64_t n)
{
    uint64_t pf[24], qf[24];
    int cn = A103338_pf(n, pf);
    uint64_t phi = n;
    for (int i = 0; i < cn; ++i) phi -= phi / pf[i];
    int cq = A103338_pf(phi, qf);
    for (uint64_t g = n - 1; g > 1; --g) {
        if (A103338_gcd(g, n) != 1) continue;
        bool ok = true;
        for (int i = 0; i < cq; ++i) {
            if (A103338_powmod(g, phi / qf[i], n) == 1) { ok = false; break; }
        }
        if (ok) return g;
    }
    return 1;
}

seq_t a(idx_t n)
{
    static uint64_t *list = NULL;
    static size_t len = 0, cap = 0;
    static uint64_t cur = 1;

    while (len < (size_t)n) {
        uint64_t m = cur++;
        uint64_t g;
        bool q = false;
        if (m == 1) { g = 0; q = true; }
        else if (m == 2) { g = 1; q = true; }
        else if (A103338_cyclic(m)) {
            g = A103338_lpr(m);
            q = !A103338_isprime(g);
        } else g = 0;
        if (q) {
            if (len == cap) {
                size_t nc = cap ? cap * 2 : 16;
                uint64_t *t = (uint64_t *)realloc(list, nc * sizeof(uint64_t));
                if (!t) exit(EXIT_FAILURE);
                list = t;
                cap = nc;
            }
            list[len++] = g;
        }
    }
    return (seq_t)list[n - 1];
}
