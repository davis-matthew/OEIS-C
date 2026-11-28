/*
 * A152863  Numbers for which A000695(p_n) are primes, where p_n is the n-th
 *          prime.
 * https://oeis.org/A152863
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A000695(prime(k)) is prime; found by a
 *            running search over primes, with results cached
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A152863_interleave(uint64_t m) {
    uint64_t r = 0, p4 = 1;
    while (m > 0) {
        if (m & 1) r += p4;
        m >>= 1;
        p4 <<= 2;
    }
    return r;
}

static uint64_t *A152863_terms = 0;
static size_t A152863_cnt = 0, A152863_cap = 0;
static uint64_t A152863_next_p = 2;   /* next candidate prime to examine */
static uint64_t A152863_pidx = 0;     /* index of primes examined so far */

seq_t a(idx_t n) {
    while (A152863_cnt < (size_t)n) {
        uint64_t p = A152863_next_p;
        while (!is_prime_u64(p)) p++;
        A152863_next_p = p + 1;
        A152863_pidx++;
        if (is_prime_u64(A152863_interleave(p))) {
            if (A152863_cnt == A152863_cap) {
                A152863_cap = A152863_cap ? A152863_cap * 2 : 64;
                A152863_terms = (uint64_t *)realloc(A152863_terms, A152863_cap * sizeof(uint64_t));
            }
            A152863_terms[A152863_cnt++] = A152863_pidx;
        }
    }
    return (seq_t)A152863_terms[n - 1];
}
