/*
 * A007529  Prime triples: p; p+2 or p+4; p+6 all prime.
 * https://oeis.org/A007529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 16, u16 n <= 368, u32 n <= 2778, u64 n <= 2791,
 *            u128 n <= 2821, big n <= 2801
 * Validated: full, timeout, 2801 terms through n = 2801 (2026-11-20)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime_u64.h"

/* Search: primes p where p+6 is prime and at least one of p+2, p+4 is prime */

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t p = 5;
    
    while (true) {
        if (is_prime_u64(p) && is_prime_u64(p + 6) && (is_prime_u64(p + 2) || is_prime_u64(p + 4))) {
            count++;
            if (count == n) {
                return (seq_t)p;
            }
        }
        p += 2;
    }
}
