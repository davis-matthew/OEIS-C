/*
 * A238713  Least member of decadal prime triples: First prime beyond
 *          10*A008470(n).
 * https://oeis.org/A238713
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = nextprime(10*A008470(n)); A008470 = m with at least 3 of
 *            10m+1,10m+3,10m+7,10m+9 prime (found by search over m == 1 mod
 *            3)
 * Range:     u8 n <= 7, u16 n <= 291, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

static uint64_t A238713_mulmod(uint64_t a, uint64_t b, uint64_t mod)
{
    return (uint64_t)((unsigned __int128)a * b % mod);
}

static uint64_t A238713_powmod(uint64_t base, uint64_t exp, uint64_t mod)
{
    uint64_t result = 1;
    base %= mod;
    while (exp) {
        if (exp & 1U) result = A238713_mulmod(result, base, mod);
        base = A238713_mulmod(base, base, mod);
        exp >>= 1U;
    }
    return result;
}

static bool A238713_isprime(uint64_t n)
{
    static const uint64_t sp[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    static const uint64_t bases[] = {2,325,9375,28178,450775,9780504,1795265022};
    if (n < 2) return false;
    for (size_t i = 0; i < sizeof(sp)/sizeof(sp[0]); ++i) {
        if (n % sp[i] == 0) return n == sp[i];
    }
    uint64_t d = n - 1, s = 0;
    while ((d & 1U) == 0U) { d >>= 1U; ++s; }
    for (size_t i = 0; i < sizeof(bases)/sizeof(bases[0]); ++i) {
        uint64_t b = bases[i] % n;
        if (b == 0U) continue;
        uint64_t x = A238713_powmod(b, d, n);
        if (x == 1U || x == n - 1) continue;
        bool composite = true;
        for (uint64_t r = 1U; r < s; ++r) {
            x = A238713_mulmod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

static uint64_t *A238713_cache = NULL;
static size_t A238713_cnt = 0, A238713_cap = 0;
static uint64_t A238713_m = 1;

seq_t a(idx_t n)
{
    while (A238713_cnt < n) {
        uint64_t m = A238713_m;
        int c = 0;
        if (A238713_isprime(10ULL * m + 1)) ++c;
        if (A238713_isprime(10ULL * m + 3)) ++c;
        if (A238713_isprime(10ULL * m + 7)) ++c;
        if (A238713_isprime(10ULL * m + 9)) ++c;
        if (c >= 3) {
            if (A238713_cnt == A238713_cap) {
                size_t nc = A238713_cap ? A238713_cap * 2 : 1024;
                A238713_cache = (uint64_t *)realloc(A238713_cache, nc * sizeof(uint64_t));
                A238713_cap = nc;
            }
            A238713_cache[A238713_cnt++] = m;
        }
        A238713_m += 3;
    }
    uint64_t p = 10ULL * A238713_cache[n - 1] + 1;
    while (!A238713_isprime(p)) p += 2;
    return (seq_t)p;
}
