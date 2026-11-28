/*
 * A161996  A (negated) characteristic function of twin composite odd numbers.
 * https://oeis.org/A161996
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 0 if both 6n-1 and 6n+1 are composite, else a(n) = 1
 *            (direct primality test by trial division)
 * Range:     u8 n <= 37317, u16 n <= 37317, u32 n <= 37317, u64 n <= 37317,
 *            u128 n <= 37317, big any n
 * Validated: full, pass, 37317 terms through n = 37317 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A161996_is_prime(uint64_t m)
{
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0 || m % 3 == 0) return false;
    for (uint64_t d = 5; d * d <= m; d += 6)
        if (m % d == 0 || m % (d + 2) == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    if (A161996_is_prime(6 * k - 1) || A161996_is_prime(6 * k + 1))
        return (seq_t)1;
    return (seq_t)0;
}
