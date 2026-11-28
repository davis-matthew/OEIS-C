/*
 * A363806  Number of divisors of n of the form 7*k + 4.
 * https://oeis.org/A363806
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = number of divisors d of n with d = 4 (mod 7), by trial
 *            division up to sqrt(n)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code stored the powers of each prime in a 10-entry array and wrote
   past it for an exponent of 10 (n = 1024). */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, d, c = 0;
    for (d = 1; d <= m / d; d++)
        if (m % d == 0) {
            if (d % 7 == 4) c++;
            if (m / d != d && (m / d) % 7 == 4) c++;
        }
    return (seq_t)c;
}
