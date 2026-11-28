/*
 * A375432  Numbers k such that A375428(k) > A375430(k).
 * https://oeis.org/A375432
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = n-th k such that e = A051903(k) (max prime exponent, 0
 *            for k=1) has e+1 not a Fibonacci number; found by incremental
 *            search with caching
 * Range:     u8 n <= 30, u16 n <= 8078, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static bool A375432_fibq(uint64_t x)
{
    uint64_t a = 1, b = 2;
    if (x == 1) return true;
    while (b < x) {
        uint64_t c = a + b;
        a = b;
        b = c;
    }
    return b == x;
}

static uint64_t A375432_maxexp(uint64_t k)
{
    uint64_t m = 0, c;
    if (k < 2) return 0;
    if ((k & 1) == 0) {
        c = 0;
        while ((k & 1) == 0) { k >>= 1; ++c; }
        m = c;
    }
    for (uint64_t p = 3; p <= k / p; p += 2) {
        if (k % p == 0) {
            c = 0;
            while (k % p == 0) { k /= p; ++c; }
            if (c > m) m = c;
        }
    }
    if (k > 1 && m < 1) m = 1;
    return m;
}

static seq_t *A375432_cache = NULL;
static size_t A375432_size = 0, A375432_cap = 0;
static uint64_t A375432_next = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A375432_size < (size_t)n) {
        uint64_t k = A375432_next;
        do {
            ++k;
        } while (A375432_fibq(A375432_maxexp(k) + 1));
        A375432_next = k;
        if (A375432_size + 1 > A375432_cap) {
            A375432_cap = A375432_cap ? A375432_cap * 2 : 64;
            A375432_cache = mem_resize(seq_t, A375432_cache, A375432_cap);
        }
        A375432_cache[A375432_size++] = (seq_t)k;
    }
    return A375432_cache[n - 1];
}
