/*
 * A134921  a(n) = A132398(n)/6.
 * https://oeis.org/A134921
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A132398(n)/6, i.e. the n-th k >= 1 such that 396*k^2 + 1
 *            is prime (found by search)
 * Range:     u8 none, u16 n <= 5, u32 n <= 564, u64 n <= 1000, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_u128, is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>
#include "../utils/is_prime_u128.h"
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

static bool A134921_isprime(seq_t n)
{
    if ((seq_t)(ULLONG_MAX) >= n) {
        return is_prime_u64((uint64_t)n);
    }
#if defined(__SIZEOF_INT128__)
    return is_prime_u128((__uint128_t)n);
#else
    for (seq_t i = 2; i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
#endif
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    static seq_t *cache = NULL;
    static size_t capacity = 0;
    static size_t count = 0;
    static seq_t last_k = 0;

    while (count < n) {
        ++last_k;
        seq_t val = (seq_t)396 * last_k * last_k + 1;
        if (A134921_isprime(val)) {
            if (count == capacity) {
                size_t new_cap = capacity ? capacity * 2 : 64;
                seq_t *tmp = mem_resize(seq_t, cache, new_cap);
                if (!tmp) exit(EXIT_FAILURE);
                cache = tmp;
                capacity = new_cap;
            }
            cache[count++] = last_k;
        }
    }
    return cache[n - 1];
}
