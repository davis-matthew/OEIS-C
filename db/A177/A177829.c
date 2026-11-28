/*
 * A177829  Positions of 2 in A176983.
 * https://oeis.org/A177829
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index i with A176983(i+1) - A176983(i) = 2, found by
 *            generating A176983 in order (primes p whose next prime above p^2
 *            is p^2+k^2)
 * Range:     u8 n <= 7, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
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

static uint64_t A177829_modpow(uint64_t base, uint64_t exp, uint64_t mod)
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

static bool A177829_isprime(uint64_t n)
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
        uint64_t x = A177829_modpow(b, d, n);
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

static uint64_t A177829_next_prime(uint64_t start)
{
    uint64_t cand = start + 1;
    if (cand <= 2)
        return 2;
    if (cand % 2 == 0)
        ++cand;
    for (;;) {
        if (A177829_isprime(cand))
            return cand;
        cand += 2;
    }
}

static uint64_t A177829_isqrt(uint64_t n)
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

/* state for generating A176983 */
static uint64_t A177829_pstart = 1;
static uint64_t A177829_prev = 0;     /* last A176983 term generated */
static uint64_t A177829_count = 0;    /* number of A176983 terms generated */

/* next term of A176983 */
static uint64_t A177829_next_A176983(void)
{
    for (;;) {
        uint64_t p = A177829_next_prime(A177829_pstart);
        A177829_pstart = p;
        uint64_t p2 = p * p;
        uint64_t q = A177829_next_prime(p2);
        uint64_t diff = q - p2;
        uint64_t r = A177829_isqrt(diff);
        if (r * r == diff)
            return p;
    }
}

static seq_t *A177829_cache = NULL;
static size_t A177829_len = 0, A177829_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    if (A177829_count == 0) {
        A177829_prev = A177829_next_A176983();
        A177829_count = 1;
    }
    while (A177829_len < (size_t)n) {
        uint64_t cur = A177829_next_A176983();
        A177829_count++;
        if (cur - A177829_prev == 2) {
            if (A177829_len + 1 > A177829_cap) {
                size_t nc = A177829_cap ? A177829_cap * 2 : 16;
                seq_t *np = mem_resize(seq_t, A177829_cache, nc);
                if (!np)
                    abort();
                A177829_cache = np;
                A177829_cap = nc;
            }
            /* position of the earlier term of the pair */
            A177829_cache[A177829_len++] = (seq_t)(A177829_count - 1);
        }
        A177829_prev = cur;
    }
    return A177829_cache[(size_t)n - 1];
}
