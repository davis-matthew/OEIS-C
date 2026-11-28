/*
 * A118140  Index of A005846(n) in the primes.
 * https://oeis.org/A118140
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = PrimePi(A005846(n)); A005846(n) = n-th prime of form
 *            k^2+k+41 (search), then prime counting
 * Range:     u8 n <= 40, u16 n <= 533, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64, prime_pi_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/prime_pi_u64.h"

static uint64_t A005846_val(idx_t n) {
    static uint64_t *cache = NULL;
    static idx_t cache_len = 0;
    static idx_t cache_cap = 0;
    static uint64_t next_k = 0;

    if (n <= cache_len) {
        return cache[n - 1];
    }

    if (cache == NULL) {
        cache_cap = 1024;
        cache = (uint64_t *)malloc(cache_cap * sizeof(uint64_t));
        if (!cache) return 0;
    }

    while (cache_len < n) {
        uint64_t c = next_k * next_k + next_k + 41;
        if (is_prime_u64(c)) {
            if (cache_len >= cache_cap) {
                idx_t new_cap = cache_cap * 2;
                uint64_t *nc = (uint64_t *)realloc(cache, new_cap * sizeof(uint64_t));
                if (!nc) return 0;
                cache = nc;
                cache_cap = new_cap;
            }
            cache[cache_len++] = c;
        }
        next_k++;
    }

    return cache[n - 1];
}

seq_t a(idx_t n) {
    uint64_t p = A005846_val(n);
    return (seq_t)prime_pi_u64(p);
}
