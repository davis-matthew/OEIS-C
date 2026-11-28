/*
 * A139752  Primes arising in A139750.
 * https://oeis.org/A139752
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn, less
 * Formula:   a(n) = sum_{i=1..r} d_i^i for the n-th number m = d_1 d_2 ...
 *            d_r in A139750 (search: sum is prime)
 * Range:     u8 n <= 22, u16 n <= 22, u32 n <= 22, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

static uint64_t A139752_digit_power_sum(uint64_t m)
{
    uint8_t d[24];
    int len = 0;
    while (m > 0) {
        d[len++] = (uint8_t)(m % 10);
        m /= 10;
    }
    uint64_t sum = 0;
    /* d[len-1] is the most significant digit, exponent 1 */
    for (int idx = 0; idx < len; ++idx) {
        int e = len - idx;          /* exponent for d[idx] */
        uint64_t p = 1;
        for (int k = 0; k < e; ++k) p *= d[idx];
        sum += p;
    }
    return sum;
}

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cap = 0;
    static size_t len = 0;
    static uint64_t last = 0;

    size_t need = (size_t)n;
    if (need == 0) return 0;
    if (cap < need) {
        size_t new_cap = cap ? cap * 2 : 128;
        if (new_cap < need) new_cap = need;
        seq_t *tmp = mem_resize(seq_t, cache, new_cap);
        if (!tmp) return 0;
        cache = tmp;
        cap = new_cap;
    }
    while (len < need) {
        ++last;
        uint64_t s = A139752_digit_power_sum(last);
        if (s >= 2 && is_prime_u64(s)) {
            cache[len++] = (seq_t)s;
        }
    }
    return cache[need - 1];
}
