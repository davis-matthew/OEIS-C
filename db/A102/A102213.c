/*
 * A102213  Numbers m with A102210(m) > 1.
 * https://oeis.org/A102213
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th m such that A102210(m) > 1, i.e. m has at least two
 *            primes p with (p & m) = p; found by incremental search over m,
 *            enumerating submasks of m
 * Range:     u8 n <= 108, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

static bool A102213_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t *A102213_terms = NULL;
static size_t A102213_cnt = 0, A102213_cap = 0;
static uint64_t A102213_next = 1;

static bool A102213_good(uint64_t m)
{
    int c = 0;
    uint64_t s = m;
    while (s) {
        if (A102213_isp(s)) {
            if (++c >= 2) return true;
        }
        s = (s - 1) & m;
    }
    return false;
}

seq_t a(idx_t n)
{
    while (A102213_cnt < (size_t)n) {
        uint64_t m = A102213_next++;
        if (A102213_good(m)) {
            if (A102213_cnt >= A102213_cap) {
                size_t nc = A102213_cap ? A102213_cap * 2 : 1024;
                uint64_t *t = (uint64_t *)realloc(A102213_terms, nc * sizeof(uint64_t));
                if (!t) return 0;
                A102213_terms = t;
                A102213_cap = nc;
            }
            A102213_terms[A102213_cnt++] = m;
        }
    }
    return (seq_t)A102213_terms[(size_t)n - 1];
}
