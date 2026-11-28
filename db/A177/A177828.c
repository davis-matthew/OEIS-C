/*
 * A177828  First differences of A176983.
 * https://oeis.org/A177828
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A176983(n+1) - A176983(n); A176983 is found by a prime
 *            search
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem, mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mulmod.h"
#include "../utils/mem.h"

static uint64_t A176983_modpow(uint64_t base, uint64_t exp, uint64_t mod)
{
    uint64_t result = 1;
    base %= mod;
    while (exp) {
        if (exp & 1)
            result = mulmod(result, base, mod);
        base = mulmod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static bool A176983_isprime(uint64_t n)
{
    if (n < 2)
        return false;
    static const uint64_t small[] = {
        2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL
    };
    for (size_t i = 0; i < sizeof small / sizeof *small; ++i) {
        if (n % small[i] == 0)
            return n == small[i];
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    static const uint64_t bases[] = {
        2ULL, 325ULL, 9375ULL, 28178ULL,
        450775ULL, 9780504ULL, 1795265022ULL
    };
    for (size_t i = 0; i < sizeof bases / sizeof *bases; ++i) {
        uint64_t b = bases[i] % n;
        if (b == 0)
            continue;
        uint64_t x = A176983_modpow(b, d, n);
        if (x == 1 || x == n - 1)
            continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite)
            return false;
    }
    return true;
}

static uint64_t A176983_nextprime(uint64_t start)
{
    uint64_t cand = start + 1;
    if (cand <= 2)
        return 2;
    if (cand % 2 == 0)
        ++cand;
    for (;;) {
        if (A176983_isprime(cand))
            return cand;
        cand += 2;
    }
}

static uint64_t A176983_isqrt(uint64_t n)
{
    if (n == 0)
        return 0;
    uint64_t x = n;
    uint64_t y = (x >> 1) + 1;
    while (y < x) {
        x = y;
        y = (x + n / x) >> 1;
    }
    return x;
}

static uint64_t *A176983_cache = NULL;
static size_t A176983_len = 0, A176983_cap = 0;
static uint64_t A176983_start = 1;

static uint64_t A176983_get(size_t n)
{
    while (A176983_len < n) {
        uint64_t p = A176983_nextprime(A176983_start);
        A176983_start = p;
        uint64_t p2 = (uint64_t)((unsigned __int128)p * p);
        uint64_t q = A176983_nextprime(p2);
        uint64_t diff = q - p2;
        uint64_t root = A176983_isqrt(diff);
        if ((unsigned __int128)root * root == diff) {
            if (A176983_len + 1 > A176983_cap) {
                size_t nc = A176983_cap ? A176983_cap * 2 : 16;
                uint64_t *np = (uint64_t *)realloc(A176983_cache, nc * sizeof(uint64_t));
                if (!np)
                    abort();
                A176983_cache = np;
                A176983_cap = nc;
            }
            A176983_cache[A176983_len++] = p;
        }
    }
    return A176983_cache[n - 1];
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    uint64_t hi = A176983_get((size_t)n + 1);
    uint64_t lo = A176983_get((size_t)n);
    return (seq_t)(hi - lo);
}
