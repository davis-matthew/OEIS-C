/*
 * A136243  Numbers k in A008864 such that k^2 - k - 1 is prime.
 * https://oeis.org/A136243
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = p + 1 where p is the n-th prime such that p^2 + p - 1 is
 *            prime (search over primes p)
 * Range:     u8 n <= 23, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   is_prime_u128, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/is_prime_u128.h"

seq_t a(idx_t n) {
    static uint64_t *terms = NULL;
    static size_t count = 0, cap = 0;
    static uint64_t next_p = 2;

    if (n < 1) return 0;
    while (count < (size_t)n) {
        uint64_t p = next_p++;
        if (!is_prime_u64(p)) continue;
        unsigned __int128 v = (unsigned __int128)p * p + p - 1;
        if (!is_prime_u128((__uint128_t)v)) continue;
        if (count == cap) {
            size_t nc = cap ? cap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(terms, nc * sizeof(uint64_t));
            if (!t) abort();
            terms = t;
            cap = nc;
        }
        terms[count++] = p + 1;
    }
    return (seq_t)terms[(size_t)(n - 1)];
}
