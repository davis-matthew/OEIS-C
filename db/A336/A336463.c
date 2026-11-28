/*
 * A336463  Numbers k for which A335915(k) = A335915(sigma(sigma(k))).
 * https://oeis.org/A336463
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A335915(k) = A335915(sigma(sigma(k)));
 *            computed by a incremental search over k, memoized
 * Range:     u8 n <= 28, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A336463_odd(uint64_t x)
{
    if (x == 0) return 0;
    while ((x & 1) == 0) x >>= 1;
    return x;
}

static uint64_t A336463_fp(uint64_t p)
{
    if (p == 2) return 1;
    return A336463_odd(p - 1) * A336463_odd(p + 1);
}

static uint64_t A336463_f(uint64_t n)
{
    uint64_t r = 1, m = n;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t f = A336463_fp(p);
            while (m % p == 0) { m /= p; r *= f; }
        }
    }
    if (m > 1) r *= A336463_fp(m);
    return r;
}

static uint64_t A336463_sigma(uint64_t n)
{
    uint64_t r = 1, m = n;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t t = 1, pw = 1;
            while (m % p == 0) { m /= p; pw *= p; t += pw; }
            r *= t;
        }
    }
    if (m > 1) r *= (m + 1);
    return r;
}

static uint64_t *A336463_terms = NULL;
static size_t A336463_cnt = 0, A336463_cap = 0;
static uint64_t A336463_next = 1;

seq_t a(idx_t n)
{
    while (A336463_cnt < (size_t)n) {
        uint64_t k = A336463_next++;
        uint64_t s2 = A336463_sigma(A336463_sigma(k));
        if (A336463_f(k) == A336463_f(s2)) {
            if (A336463_cnt == A336463_cap) {
                A336463_cap = A336463_cap ? A336463_cap * 2 : 256;
                A336463_terms = (uint64_t *)realloc(A336463_terms, A336463_cap * sizeof(uint64_t));
            }
            A336463_terms[A336463_cnt++] = k;
        }
    }
    return (seq_t)A336463_terms[n - 1];
}
