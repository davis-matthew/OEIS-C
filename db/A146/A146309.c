/*
 * A146309  a(n) = indices where primes occurred in A146306.
 * https://oeis.org/A146309
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th (offset 0) index m >= 1 such that the denominator of
 *            (m-6)/(2m), i.e. 2m/gcd(|m-6|,2m) = A146307(m), is prime; found
 *            by a scan with memoization
 * Range:     u8 n <= 42, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t A146309_gcd(idx_t x, idx_t y)
{
    while (y) { idx_t t = x % y; x = y; y = t; }
    return x;
}

static bool A146309_isprime(idx_t d)
{
    if (d < 2) return false;
    if (d % 2 == 0) return d == 2;
    for (idx_t p = 3; p <= d / p; p += 2)
        if (d % p == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    static idx_t *terms = 0;
    static size_t cnt = 0, cap = 0;
    static idx_t scanned = 0;

    while (cnt <= (size_t)n) {
        idx_t m = ++scanned;
        idx_t diff = m >= 6 ? m - 6 : 6 - m;
        idx_t den = 2 * m / A146309_gcd(diff, 2 * m);
        if (A146309_isprime(den)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (idx_t *)realloc(terms, cap * sizeof(idx_t));
            }
            terms[cnt++] = m;
        }
    }
    return (seq_t)terms[n];
}
