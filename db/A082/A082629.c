/*
 * A082629  Duplicate of A028979.
 * https://oeis.org/A082629
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   search - step through consecutive primes p < q, form p*q, keep
 *            the products that read the same backwards in base 10 (same as
 *            A028979)
 * Range:     i8 n <= 2, i16 n <= 3, i32 n <= 5, i64 n <= 6, i128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   is_palindrome_u64, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/is_palindrome_u64.h"

seq_t a(idx_t n) {
    static uint64_t *cache = NULL;
    static size_t sz = 0, cap = 0;
    static uint64_t prev = 2, cand = 3;

    if (cache == NULL) {
        cap = 16;
        cache = (uint64_t *)malloc(cap * sizeof(uint64_t));
    }
    while (sz < (size_t)n) {
        uint64_t q = cand;
        while (!is_prime_u64(q)) q += (q == 2) ? 1 : 2;
        cand = q + 2;
        uint64_t prod = prev * q;
        prev = q;
        if (is_palindrome_u64((unsigned long long)prod)) {
            if (sz == cap) {
                cap *= 2;
                cache = (uint64_t *)realloc(cache, cap * sizeof(uint64_t));
            }
            cache[sz++] = prod;
        }
    }
    return (seq_t)cache[(size_t)(n - 1)];
}
