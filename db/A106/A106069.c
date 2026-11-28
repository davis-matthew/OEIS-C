/*
 * A106069  Primes p such that 3*p + 8 and 8*p + 3 are primes.
 * https://oeis.org/A106069
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 19, u16 n <= 535, u32 n <= 3300, u64 n <= 3353,
 *            u128 n <= 3347, big n <= 3301
 * Validated: full, timeout, 3301 terms through n = 3301 (2026-11-20)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Sequence A106069: primes p such that 3p+8 and 8p+3 are primes. */
/* Implementation: search over primes, testing the two linear forms. */

#include <stdint.h>
#include <stdbool.h>
#include <limits.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    idx_t found = 0;
    uint64_t p = 2;

    while (1) {
        if (is_prime_u64(p)) {
            unsigned __int128 t1 = (unsigned __int128)3 * p + 8;
            unsigned __int128 t2 = (unsigned __int128)8 * p + 3;

            if (t1 <= UINT64_MAX && t2 <= UINT64_MAX) {
                if (is_prime_u64((uint64_t)t1) && is_prime_u64((uint64_t)t2)) {
                    ++found;
                    if (found == n)
                        return (seq_t)p;
                }
            }
        }

        if (p == 2)
            p = 3;
        else
            p += 2;   /* skip even numbers */
    }
}
