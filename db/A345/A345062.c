/*
 * A345062  a(n) = A071324(n) / gcd(A071324(n), A206369(n)).
 * https://oeis.org/A345062
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A071324(n) / gcd(A071324(n), A206369(n)), where
 *            A071324(n) is the alternating sum of the divisors of n taken
 *            from largest to smallest, and A206369 is multiplicative with
 *            A206369(p^e) = p^e - p^(e-1) + ... + (-1)^e
 * Range:     u8 n <= 391, u16 n <= 14161, u32 n <= 14161, u64 n <= 14161,
 *            u128 n <= 14161, big any n
 * Validated: full, pass, 14161 terms through n = 14161 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* A071324(n): alternating sum of divisors, largest first (0 < result <= n) */
static uint64_t A071324_u64(uint64_t n)
{
    size_t cap = 64, cs = 0, cl = 0;
    uint64_t *small = (uint64_t *)malloc(cap * sizeof(uint64_t));
    uint64_t *large = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t d = 1; d <= n / d; d++) {
        if (n % d == 0) {
            if (cs == cap || cl == cap) {
                cap *= 2;
                small = (uint64_t *)realloc(small, cap * sizeof(uint64_t));
                large = (uint64_t *)realloc(large, cap * sizeof(uint64_t));
            }
            small[cs++] = d;
            if (d != n / d) large[cl++] = n / d;
        }
    }
    /* descending order: large[0..cl-1] (already descending), then small reversed */
    uint64_t sum = 0;
    bool add = true;
    for (size_t i = 0; i < cl; i++) {
        if (add) sum += large[i]; else sum -= large[i];
        add = !add;
    }
    for (size_t i = cs; i-- > 0;) {
        if (add) sum += small[i]; else sum -= small[i];
        add = !add;
    }
    free(small);
    free(large);
    return sum;
}

/* A206369(n): multiplicative, p^e -> p^e - p^(e-1) + ... +/- 1 */
static uint64_t A206369_u64(uint64_t n)
{
    uint64_t res = 1, m = n;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            uint64_t s = 1, pk = 1;
            while (m % p == 0) {
                m /= p;
                pk *= p;
                s = pk - s;
            }
            res *= s;
        }
    }
    if (m > 1) res *= (m - 1);
    return res;
}

static uint64_t A345062_gcd_u64(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t x = A071324_u64((uint64_t)n);
    uint64_t y = A206369_u64((uint64_t)n);
    uint64_t g = A345062_gcd_u64(x, y);
    return (seq_t)(x / g);
}
