/*
 * A335869  Primitive terms of A275608.
 * https://oeis.org/A335869
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k in A275608 such that no proper divisor of k is in
 *            A275608 (search; A275608 is closed under multiples, so only k/p
 *            for primes p|k are checked)
 * Range:     u8 n <= 53, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A335869_in_set(uint64_t k)
{
    /* 1 if k divides no left factorial sum, i.e. k in A275608 */
    uint64_t sum = 0, fact = 1 % k;
    for (uint64_t m = 1; m <= k; m++) {
        sum = (sum + fact) % k;
        if (sum == 0) return 0;
        fact = (fact * m) % k;
        if (fact == 0) return 1;
    }
    return 1;
}

static uint64_t *A335869_terms = 0;
static uint64_t A335869_count = 0, A335869_cap = 0, A335869_next = 2;

static int A335869_primitive(uint64_t k)
{
    if (!A335869_in_set(k)) return 0;
    uint64_t r = k;
    for (uint64_t p = 2; p * p <= r; p++) {
        if (r % p == 0) {
            while (r % p == 0) r /= p;
            if (A335869_in_set(k / p)) return 0;
        }
    }
    if (r > 1 && r != k) {
        if (A335869_in_set(k / r)) return 0;
    } else if (r > 1 && r == k) {
        /* k prime: proper divisor is 1, which is not in the set */
    }
    return 1;
}

seq_t a(idx_t n)
{
    while (A335869_count < (uint64_t)n) {
        uint64_t k = A335869_next++;
        if (A335869_primitive(k)) {
            if (A335869_count == A335869_cap) {
                A335869_cap = A335869_cap ? A335869_cap * 2 : 256;
                A335869_terms = (uint64_t *)realloc(A335869_terms, A335869_cap * sizeof(uint64_t));
            }
            A335869_terms[A335869_count++] = k;
        }
    }
    return (seq_t)A335869_terms[n - 1];
}
