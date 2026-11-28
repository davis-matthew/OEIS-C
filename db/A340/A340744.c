/*
 * A340744  Primes in A340618, in the order in which they occur.
 * https://oeis.org/A340744
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A316650(A340618(n)); computed by a search over k = 1, 2,
 *            ... keeping the primes A316650(k) in order
 * Range:     u8 n <= 40, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A340744_val(uint64_t n)
{
    uint64_t sum = 0, tmp = n;
    while (tmp) {
        sum += tmp % 10;
        tmp /= 10;
    }
    uint64_t q = n / sum;
    uint64_t r = n % sum;
    uint64_t pow10 = 10, t = r;
    while (t >= 10) {
        t /= 10;
        pow10 *= 10;
    }
    return q * pow10 + r;
}

static uint64_t *A340744_cache = 0;
static size_t A340744_cnt = 0;
static size_t A340744_cap = 0;
static uint64_t A340744_next = 1;

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    while (A340744_cnt < (size_t)n) {
        uint64_t k = A340744_next++;
        uint64_t v = A340744_val(k);
        if (is_prime_u64(v)) {
            if (A340744_cnt == A340744_cap) {
                size_t nc = A340744_cap ? A340744_cap * 2 : 1024;
                uint64_t *p = (uint64_t *)realloc(A340744_cache, nc * sizeof(uint64_t));
                if (!p)
                    return 0;
                A340744_cache = p;
                A340744_cap = nc;
            }
            A340744_cache[A340744_cnt++] = v;
        }
    }
    return (seq_t)A340744_cache[n - 1];
}
