/*
 * A292385  a(1) = 0, a(2) = 1, and for n > 2, a(n) = 2*a(A252463(n)) + [n ==
 *          1 (mod 4)].
 * https://oeis.org/A292385
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 0, a(2) = 1, a(n) = 2*a(A252463(n)) + [n == 1 (mod 4)]
 *            for n > 2
 * Range:     u8 n <= 22, u16 n <= 58, u32 n <= 136, u64 n <= 312,
 *            u128 n <= 726, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime.h"

static uint64_t A292385_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

/* A252463 for n >= 2 */
static uint64_t A292385_A252463(uint64_t n)
{
    uint64_t m, p, result;
    if ((n & 1u) == 0u) return n >> 1;
    m = n;
    result = 1;
    p = 3;
    while (p <= m / p) {
        if (m % p == 0) {
            uint64_t base = A292385_prev_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= base;
            }
        }
        p += 2;
    }
    if (m > 1) result *= A292385_prev_prime(m);
    return result;
}

seq_t a(idx_t n)
{
    unsigned char bits[4096];
    int k = 0;
    uint64_t m = (uint64_t)n;
    seq_t v;
    if (m < 1) return (seq_t)0;
    while (m > 2) {
        bits[k++] = (unsigned char)((m & 3u) == 1u);
        m = A292385_A252463(m);
    }
    v = (m == 1) ? (seq_t)0 : (seq_t)1;
    while (k > 0) {
        --k;
        v = v * 2 + (seq_t)bits[k];
    }
    return v;
}
