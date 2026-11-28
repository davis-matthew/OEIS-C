/*
 * A174048  Prime(A173919(n)).
 * https://oeis.org/A174048
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = prime(A173919(n)), where A173919 lists k such that k or
 *            k+1 is prime; computed by search/sieve
 * Range:     u8 n <= 31, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   is_prime, mem, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/is_prime.h"
#include "../utils/nth_prime.h"
#include "../utils/mem.h"

static idx_t A173919_a(idx_t n)
{
    static idx_t *cache      = NULL;
    static size_t cache_size = 0;
    static size_t cache_cap  = 0;
    static idx_t  next_test  = 2;

    if (n == 0) return 0;

    if (cache_size == 0) {
        cache_cap = 64;
        cache = mem_new(idx_t, cache_cap);
        if (!cache) return 0;
        cache[0] = 1;
        cache_size = 1;
    }

    while (cache_size < n) {
        bool ok = is_prime(next_test) || is_prime(next_test + 1);
        if (ok) {
            if (cache_size == cache_cap) {
                cache_cap = cache_cap * 2;
                idx_t *tmp = mem_resize(idx_t, cache, cache_cap);
                if (!tmp) return 0;
                cache = tmp;
            }
            cache[cache_size++] = next_test;
        }
        ++next_test;
    }
    return cache[n - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t k = A173919_a(n);
    return (seq_t)nth_prime(k);
}
