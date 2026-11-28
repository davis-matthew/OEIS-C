/*
 * A377083  Number of iterations required for elated number A376272(n) to
 *          converge to 1.
 * https://oeis.org/A377083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of iterations of the A376270 map (k ->
 *            leading_digit(k)*sum of squares of digits of k) needed to take
 *            the n-th elated number A376272(n) to 1; found by search with
 *            Floyd cycle detection
 * Range:     u8 n <= 7832, u16 n <= 7832, u32 n <= 7832, u64 n <= 7832,
 *            u128 n <= 7832, big any n
 * Validated: full, pass, 7832 terms through n = 7832 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A377083_f(uint64_t n)
{
    uint64_t sum = 0, t = n;
    while (t > 0) {
        uint64_t d = t % 10;
        sum += d * d;
        t /= 10;
    }
    t = n;
    while (t >= 10) t /= 10;
    return t * sum;
}

static int A377083_elated(uint64_t n)
{
    uint64_t tort = n, hare = n;
    for (;;) {
        tort = A377083_f(tort);
        hare = A377083_f(A377083_f(hare));
        if (tort == hare) break;
    }
    return tort == 1;
}

static uint64_t *A377083_terms = 0;
static size_t A377083_count = 0, A377083_cap = 0;
static uint64_t A377083_next = 1;

seq_t a(idx_t n)
{
    while (A377083_count < (size_t)n) {
        if (A377083_elated(A377083_next)) {
            if (A377083_count == A377083_cap) {
                size_t nc = A377083_cap ? A377083_cap * 2 : 1024;
                A377083_terms = (uint64_t *)realloc(A377083_terms, nc * sizeof(uint64_t));
                A377083_cap = nc;
            }
            A377083_terms[A377083_count++] = A377083_next;
        }
        A377083_next++;
    }
    uint64_t x = A377083_terms[(size_t)n - 1];
    unsigned steps = 0;
    while (x != 1) {
        x = A377083_f(x);
        steps++;
    }
    return (seq_t)steps;
}
