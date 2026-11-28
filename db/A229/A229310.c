/*
 * A229310  Primitive numbers in A229306.
 * https://oeis.org/A229310
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that A031971(6k) <> k (mod 6k) (i.e. k
 *            in A229306) and k is not a multiple of a smaller such term;
 *            computed by a search using per-prime-power sums
 * Range:     u8 n <= 9, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t P_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t P_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = P_mulmod(r, b, m);
        b = P_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static uint64_t P_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

/* sum_{k<L} r^k mod q */
static uint64_t P_geom(uint64_t r, uint64_t L, uint64_t q)
{
    if (L == 0) return 0;
    if (L & 1) {
        return (1 + P_mulmod(r, P_geom(r, L - 1, q), q)) % q;
    } else {
        uint64_t h = P_geom(r, L / 2, q);
        uint64_t f = (1 + P_powmod(r, L / 2, q)) % q;
        return P_mulmod(h, f, q);
    }
}

/* sum_{j=1..q} j^m mod q, q = p^e exactly dividing m (m>=e) */
static uint64_t P_T(uint64_t p, uint64_t q, uint64_t m)
{
    if (p == 2) {
        uint64_t s = 0;
        for (uint64_t j = 1; j < q; j += 2) {
            s += P_powmod(j, m, q);
            if (s >= q) s -= q;
        }
        return s;
    }
    uint64_t fac[20];
    int nf = 0;
    uint64_t x = p - 1;
    for (uint64_t f = 2; f * f <= x; ++f) {
        if (x % f == 0) {
            fac[nf++] = f;
            while (x % f == 0) x /= f;
        }
    }
    if (x > 1) fac[nf++] = x;
    uint64_t g = 2;
    for (;; ++g) {
        int ok = 1;
        if (g % p == 0) continue;
        for (int i = 0; i < nf; ++i) {
            if (P_powmod(g, (p - 1) / fac[i], p) == 1) { ok = 0; break; }
        }
        if (ok) break;
    }
    if (P_powmod(g, p - 1, p * p) == 1) g += p;
    uint64_t phi = q / p * (p - 1);
    uint64_t d = P_gcd(m, phi);
    uint64_t L = phi / d;
    uint64_t r = P_powmod(g, m, q);
    uint64_t G = P_geom(r, L, q);
    return P_mulmod(d % q, G, q);
}

static int P_member(uint64_t n)
{
    uint64_t m = 6 * n;
    uint64_t rem = m;
    for (uint64_t p = 2; rem > 1; ++p) {
        if (p * p > rem) p = rem;
        if (rem % p == 0) {
            uint64_t q = 1;
            while (rem % p == 0) { rem /= p; q *= p; }
            uint64_t T = P_T(p, q, m);
            uint64_t S = P_mulmod((m / q) % q, T, q);
            if (S != n % q) return 1;
        }
    }
    return 0;
}

static uint64_t *P_terms = 0;
static size_t P_cnt = 0, P_cap = 0;
static uint64_t P_next = 1;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (P_cnt < (size_t)n) {
        uint64_t c = P_next++;
        int mult = 0;
        for (size_t i = 0; i < P_cnt; ++i) {
            if (c % P_terms[i] == 0) { mult = 1; break; }
        }
        if (mult) continue;
        if (P_member(c)) {
            if (P_cnt == P_cap) {
                P_cap = P_cap ? P_cap * 2 : 256;
                P_terms = (uint64_t *)realloc(P_terms, P_cap * sizeof(uint64_t));
            }
            P_terms[P_cnt++] = c;
        }
    }
    return (seq_t)P_terms[n - 1];
}
