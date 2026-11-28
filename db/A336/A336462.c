/*
 * A336462  Numbers k for which A335915(sigma(k)) = A335915(sigma(sigma(k))).
 * https://oeis.org/A336462
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A335915(sigma(k)) = A335915(sigma(sigma(k)));
 *            computed by a search over k with cached terms
 * Range:     u8 n <= 35, u16 n <= 1220, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 A336462_u128;

static uint64_t A336462_odd(uint64_t x)
{
    if (x == 0) return 0;
    while ((x & 1) == 0) x >>= 1;
    return x;
}

static uint64_t A336462_sigma(uint64_t n)
{
    uint64_t s = 1;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            uint64_t term = 1, pw = 1;
            while (n % p == 0) {
                n /= p;
                pw *= p;
                term += pw;
            }
            s *= term;
        }
    }
    if (n > 1) s *= (n + 1);
    return s;
}

static A336462_u128 A336462_f(uint64_t m)
{
    A336462_u128 r = 1;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            A336462_u128 f = (p == 2) ? (A336462_u128)1
                : (A336462_u128)A336462_odd(p - 1) * (A336462_u128)A336462_odd(p + 1);
            while (m % p == 0) {
                m /= p;
                r *= f;
            }
        }
    }
    if (m > 1) {
        if (m != 2)
            r *= (A336462_u128)A336462_odd(m - 1) * (A336462_u128)A336462_odd(m + 1);
    }
    return r;
}

static uint64_t *A336462_terms = 0;
static uint64_t A336462_count = 0, A336462_cap = 0, A336462_next = 1;

seq_t a(idx_t n)
{
    while (A336462_count < (uint64_t)n) {
        uint64_t k = A336462_next++;
        uint64_t s1 = A336462_sigma(k);
        uint64_t s2 = A336462_sigma(s1);
        if (A336462_f(s1) == A336462_f(s2)) {
            if (A336462_count == A336462_cap) {
                A336462_cap = A336462_cap ? A336462_cap * 2 : 1024;
                A336462_terms = (uint64_t *)realloc(A336462_terms, A336462_cap * sizeof(uint64_t));
            }
            A336462_terms[A336462_count++] = k;
        }
    }
    return (seq_t)A336462_terms[n - 1];
}
