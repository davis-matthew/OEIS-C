/*
 * A130451  Number of divisors of A123193(n).
 * https://oeis.org/A130451
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A000005(A123193(n)); A123193 = numbers whose divisor
 *            count is a Fibonacci number, found by search
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A130451_terms = NULL;
static size_t A130451_len = 0, A130451_cap = 0;
static uint64_t A130451_cand = 1;

static uint64_t A130451_dcount(uint64_t m)
{
    uint64_t d = 1, p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            d *= (e + 1);
        }
    }
    if (m > 1) d *= 2;
    return d;
}

static int A130451_is_fib(uint64_t x)
{
    uint64_t a = 1, b = 2;
    if (x == 1) return 1;
    while (b < x) { uint64_t c = a + b; a = b; b = c; }
    return b == x;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A130451_len < (size_t)n) {
        uint64_t d = A130451_dcount(A130451_cand);
        if (A130451_is_fib(d)) {
            if (A130451_len == A130451_cap) {
                size_t nc = A130451_cap ? A130451_cap * 2 : 64;
                uint64_t *p = (uint64_t *)realloc(A130451_terms, nc * sizeof(uint64_t));
                if (!p) exit(EXIT_FAILURE);
                A130451_terms = p;
                A130451_cap = nc;
            }
            A130451_terms[A130451_len++] = A130451_cand;
        }
        A130451_cand++;
    }
    return (seq_t)A130451_dcount(A130451_terms[n - 1]);
}
