/*
 * A152079  Primes p such that A000695(p) are also prime.
 * https://oeis.org/A152079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that A000695(p) is prime, where
 *            A000695(p) spreads the bits of p into base 4; found by a search
 *            over primes p with Miller-Rabin tests
 * Range:     u8 n <= 21, u16 n <= 930, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mulmod.h"

static uint64_t A152079_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = mulmod(r, b, m);
        b = mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A152079_isprime(uint64_t n)
{
    static const uint64_t sp[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return false;
    for (size_t i = 0; i < 12; ++i) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (size_t i = 0; i < 12; ++i) {
        uint64_t x = A152079_powmod(sp[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t A152079_spread(uint64_t m)
{
    uint64_t v = 0, pw = 1;
    while (m) {
        if (m & 1) v += pw;
        pw <<= 2;
        m >>= 1;
    }
    return v;
}

static uint64_t *A152079_cache = NULL;
static size_t A152079_len = 0, A152079_cap = 0;
static uint64_t A152079_next = 3;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A152079_len < (size_t)n) {
        uint64_t p = A152079_next;
        A152079_next += 2;
        if (!A152079_isprime(p)) continue;
        if (!A152079_isprime(A152079_spread(p))) continue;
        if (A152079_len == A152079_cap) {
            size_t nc = A152079_cap ? A152079_cap * 2 : 64;
            uint64_t *np = (uint64_t *)realloc(A152079_cache, nc * sizeof(uint64_t));
            if (!np) abort();
            A152079_cache = np;
            A152079_cap = nc;
        }
        A152079_cache[A152079_len++] = p;
    }
    return (seq_t)A152079_cache[n - 1];
}
