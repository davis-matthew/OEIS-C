/*
 * A160691  a(n) = the number of divisors of A160689(n) = the number of
 *          divisors of A160690(n).
 * https://oeis.org/A160691
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = d(b(n)) where b = A160689: b(1)=1, b(n) = smallest x>0
 *            with d(x) = d(b(1)+...+b(n-1)+x); computed by search
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t A160691_dcount(uint64_t n) {
    uint32_t r = 1;
    uint64_t p;
    if (n <= 1) return 1;
    for (p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            uint32_t e = 0;
            while (n % p == 0) { n /= p; ++e; }
            r *= (e + 1);
        }
        if (p == 2) { p = 2; }
    }
    if (n > 1) r *= 2;
    return r;
}

static uint32_t *A160691_cache = NULL;
static size_t A160691_size = 0;
static size_t A160691_cap = 0;
static uint64_t A160691_sum = 0;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while ((idx_t)A160691_size < n) {
        uint64_t x = 1;
        uint32_t dx;
        for (;; ++x) {
            dx = A160691_dcount(x);
            if (dx == A160691_dcount(A160691_sum + x)) break;
        }
        if (A160691_size == A160691_cap) {
            size_t nc = A160691_cap ? A160691_cap * 2 : 64;
            uint32_t *t = (uint32_t *)realloc(A160691_cache, nc * sizeof(uint32_t));
            if (!t) abort();
            A160691_cache = t;
            A160691_cap = nc;
        }
        A160691_cache[A160691_size++] = dx;
        A160691_sum += x;
    }
    return (seq_t)A160691_cache[n - 1];
}
