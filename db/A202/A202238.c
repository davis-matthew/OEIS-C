/*
 * A202238  Characteristic function of positive integers not prime and not a
 *          power of 2.
 * https://oeis.org/A202238
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 1 if n is not prime and not a power of 2; otherwise a(n)
 *            = 0
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-20)
 * Helpers:   is_pow2, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_pow2.h"
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    if (is_prime(n))
        return 0;
    if (is_pow2((seq_t)n))
        return 0;
    return 1;
}
