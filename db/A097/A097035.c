/*
 * A097035  Initial values for the iteration of the function f(x) = A063919(x)
 *          such that the iteration ends in a 5-cycle, i.e., in A097024.
 * https://oeis.org/A097035
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 whose iteration of f(x) = A063919(x) (sum of
 *            proper unitary divisors) ends in a 5-cycle; computed by search
 * Range:     u8 none, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A097035_f(uint64_t n) {
    if (n == 1) return 1;
    uint64_t temp = n, prod = 1, p = 2;
    while (p <= temp / p) {
        if (temp % p == 0) {
            uint64_t power = 1;
            while (temp % p == 0) {
                temp /= p;
                power *= p;
            }
            prod *= 1 + power;
        }
        p += (p == 2 ? 1 : 2);
    }
    if (temp > 1) prod *= 1 + temp;
    return prod - n;
}

static int A097035_test(uint64_t m) {
    uint64_t x = m;
    const uint64_t CAP = 100000000000ULL;
    int i;
    for (i = 0; i < 200; i++) {
        uint64_t y = A097035_f(x);
        if (y == x || y == 1) return 0;
        if (y > CAP) return 0;
        x = y;
    }
    uint64_t y = x;
    for (i = 0; i < 5; i++) {
        y = A097035_f(y);
        if (y > CAP) return 0;
    }
    if (y != x) return 0;
    if (A097035_f(x) == x) return 0;
    return 1;
}

static uint64_t *A097035_terms = 0;
static uint64_t A097035_cnt = 0, A097035_cap = 0, A097035_next = 2;

seq_t a(idx_t n) {
    while (A097035_cnt < (uint64_t)n) {
        if (A097035_test(A097035_next)) {
            if (A097035_cnt == A097035_cap) {
                A097035_cap = A097035_cap ? A097035_cap * 2 : 256;
                A097035_terms = (uint64_t *)realloc(A097035_terms, A097035_cap * sizeof(uint64_t));
            }
            A097035_terms[A097035_cnt++] = A097035_next;
        }
        A097035_next++;
    }
    return (seq_t)A097035_terms[n - 1];
}
