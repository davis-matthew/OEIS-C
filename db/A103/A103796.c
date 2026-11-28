/*
 * A103796  Indices of n such that A019565(n)+1 is prime.
 * https://oeis.org/A103796
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th (0-based) m >= 0 such that A019565(m)+1 is prime;
 *            found by a sequential search over m with a primality test
 * Range:     u8 n <= 53, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   is_prime_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u128.h"

static const uint32_t A103796_primes[32] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131
};

static unsigned __int128 A103796_A019565(uint64_t m)
{
    unsigned __int128 r = 1;
    int bit = 0;
    while (m != 0) {
        if (m & 1ULL) r *= (unsigned __int128)A103796_primes[bit];
        m >>= 1;
        ++bit;
    }
    return r;
}

#define A103796_CAP 8192
static uint64_t A103796_cache[A103796_CAP];
static uint64_t A103796_count = 0;
static uint64_t A103796_next = 0;

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    if (k < A103796_count) return (seq_t)A103796_cache[k];

    uint64_t found = A103796_count;
    uint64_t m = A103796_next;
    for (;;) {
        unsigned __int128 v = A103796_A019565(m) + 1;
        if (is_prime_u128((__uint128_t)v)) {
            if (found < A103796_CAP) {
                A103796_cache[found] = m;
                A103796_count = found + 1;
                A103796_next = m + 1;
            }
            if (found == k) return (seq_t)m;
            ++found;
        }
        ++m;
        if (found >= A103796_CAP && found == A103796_count) {
            /* cache full: continue scanning without storing */
        }
    }
}
