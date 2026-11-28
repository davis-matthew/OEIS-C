/*
 * A181520  2*A181518(n)-A181516(n).
 * https://oeis.org/A181520
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A181518(n) - A181516(n) = popcount(m), where m is the
 *            n-th number with 2*m - popcount(m) prime (found by search with a
 *            primality test)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    static unsigned char *cache = NULL;
    static size_t size = 0, cap = 0;
    static uint64_t next_m = 1;

    if (n == 0) return (seq_t)0;

    while (size < (size_t)n) {
        uint64_t m = next_m++;
        unsigned pc = (unsigned)__builtin_popcountll(m);
        uint64_t v = 2 * m - pc;
        if (is_prime_u64(v)) {
            if (size == cap) {
                size_t nc = cap ? cap * 2 : 64;
                unsigned char *t = (unsigned char *)realloc(cache, nc);
                if (!t) return (seq_t)0;
                cache = t;
                cap = nc;
            }
            cache[size++] = (unsigned char)pc;
        }
    }
    return (seq_t)cache[n - 1];
}
