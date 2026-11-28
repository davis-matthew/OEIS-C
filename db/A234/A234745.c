/*
 * A234745  Blue-code restricted to reducible polynomials over GF(2): a(n) =
 *          A193231(A091242(n)).
 * https://oeis.org/A234745
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A193231(A091242(n)); A091242(n) is found by a sieve-like
 *            search for the n-th reducible GF(2) polynomial, then A193231
 *            substitutes x+1 for x
 * Range:     u8 n <= 213, u16 n <= 15005, u32 n <= 15005, u64 n <= 15005,
 *            u128 n <= 15005, big any n
 * Validated: full, pass, 15005 terms through n = 15005 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned A234745_bl(uint64_t x)
{
    unsigned r = 0;
    while (x) { r++; x >>= 1; }
    return r;
}

static uint64_t A234745_mod(uint64_t r, uint64_t d)
{
    unsigned dd = A234745_bl(d);
    while (r && A234745_bl(r) >= dd)
        r ^= d << (A234745_bl(r) - dd);
    return r;
}

static bool A234745_reducible(uint64_t p)
{
    if (p < 4) return false;
    unsigned deg = A234745_bl(p) - 1;
    if ((p & 1) == 0) return true;            /* divisible by x */
    for (unsigned d = 1; d <= deg / 2; ++d) {
        uint64_t s = (uint64_t)1 << d, e = ((uint64_t)1 << (d + 1)) - 1;
        for (uint64_t q = s; q <= e; ++q)
            if (A234745_mod(p, q) == 0) return true;
    }
    return false;
}

static seq_t A234745_blue(uint64_t t)
{
    seq_t res = 0, mask = 1;
    while (t) {
        if (t & 1) res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

static uint64_t *A234745_cache = NULL;
static size_t A234745_len = 0, A234745_cap = 0;
static uint64_t A234745_last = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A234745_len < (size_t)n) {
        ++A234745_last;
        if (A234745_reducible(A234745_last)) {
            if (A234745_len == A234745_cap) {
                size_t nc = A234745_cap ? A234745_cap * 2 : 64;
                uint64_t *np = (uint64_t *)realloc(A234745_cache, nc * sizeof(uint64_t));
                if (!np) exit(1);
                A234745_cache = np;
                A234745_cap = nc;
            }
            A234745_cache[A234745_len++] = A234745_last;
        }
    }
    return A234745_blue(A234745_cache[n - 1]);
}
