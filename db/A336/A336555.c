/*
 * A336555  Numbers k for which A326144(k) <> A336566(k).
 * https://oeis.org/A336555
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with gcd(k-rad(k), |sigma(k)-rad(k)-k|) <>
 *            gcd(A057723(k)-k, |k-(sigma(k)-A057723(k))|); found by a
 *            memoized linear search over k
 * Range:     u8 n <= 19, u16 n <= 8824, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A336555_absdiff(uint64_t x, uint64_t y)
{
    return x >= y ? x - y : y - x;
}

static uint64_t A336555_gcd(uint64_t x, uint64_t y)
{
    while (y != 0) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static int A336555_differs(uint64_t k)
{
    uint64_t m = k, sigma = 1, rad = 1, core = 1;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            uint64_t sum_all = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= p;
                sum_all += pw;
            }
            sigma *= sum_all;
            core *= (sum_all - 1);
            rad *= p;
        }
    }
    if (m > 1) {
        sigma *= (m + 1);
        core *= m;
        rad *= m;
    }
    uint64_t g1 = A336555_gcd(A336555_absdiff(k, rad),
                              A336555_absdiff(sigma, rad + k));
    uint64_t S = sigma - core;
    uint64_t g2 = A336555_gcd(A336555_absdiff(core, k),
                              A336555_absdiff(k, S));
    return g1 != g2;
}

static uint64_t *A336555_terms = NULL;
static uint64_t A336555_count = 0;
static uint64_t A336555_cap = 0;
static uint64_t A336555_next = 1;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A336555_count < (uint64_t)n) {
        uint64_t k = A336555_next++;
        if (A336555_differs(k)) {
            if (A336555_count == A336555_cap) {
                A336555_cap = A336555_cap ? A336555_cap * 2 : 1024;
                A336555_terms = (uint64_t *)realloc(A336555_terms,
                                    A336555_cap * sizeof(uint64_t));
            }
            A336555_terms[A336555_count++] = k;
        }
    }
    return (seq_t)A336555_terms[n - 1];
}
