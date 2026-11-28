/*
 * A064921  Iterate A064920 until a prime is reached.
 * https://oeis.org/A064921
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n if n is prime, else a(A064920(n)), where A064920(n) =
 *            n/gpf(n) + gpf(n) - 1 (computed by iterating until a prime)
 * Range:     u8 n <= 256, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   largest_prime_factor
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/largest_prime_factor.h"

seq_t a(idx_t n)
{
    if (n < 2)
        return 0;  /* behavior below the offset is undefined */

    uint64_t m = (uint64_t)n;
    for (;;) {
        uint64_t g = largest_prime_factor(m);
        if (g == m)          /* m is prime */
            break;
        m = m / g + g - 1;   /* A064920(m) < m for composite m */
    }

    return (seq_t)m;
}
