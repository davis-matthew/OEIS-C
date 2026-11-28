/*
 * A152080  Composite numbers c for which A000695(c) is prime.
 * https://oeis.org/A152080
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th composite c such that A000695(c) is prime
 *            (A000695(c) computed in uint64_t)
 * Range:     u8 n <= 12, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   is_prime, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"
#include "../utils/is_prime_u64.h"

/* A000695 over uint64_t: replace each binary 1 bit at position j by 4^j */
static uint64_t A000695_u64(uint64_t n) {
    uint64_t result = 0;
    uint64_t p4 = 1;
    while (n > 0) {
        if (n & 1) result += p4;
        n >>= 1;
        p4 <<= 2;
    }
    return result;
}

static uint64_t *A152080_cache = 0;
static size_t A152080_cnt = 0, A152080_cap = 0;
static uint64_t A152080_next = 4;

seq_t a(idx_t n) {
    while (A152080_cnt < (size_t)n) {
        uint64_t c = A152080_next++;
        if (is_prime((idx_t)c)) continue;
        if (is_prime_u64(A000695_u64(c))) {
            if (A152080_cnt == A152080_cap) {
                A152080_cap = A152080_cap ? A152080_cap * 2 : 256;
                A152080_cache = (uint64_t *)realloc(A152080_cache, A152080_cap * sizeof(uint64_t));
            }
            A152080_cache[A152080_cnt++] = c;
        }
    }
    return (seq_t)A152080_cache[n - 1];
}
