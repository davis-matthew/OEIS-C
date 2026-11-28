/*
 * A354983  a(n) = 1 if n is thrice a prime power congruent to 1 (mod 3),
 *          otherwise 0.
 * https://oeis.org/A354983
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if n is thrice a prime power congruent to 1 (mod 3),
 *            otherwise 0
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n % 3 != 0)
        return 0;
    idx_t t = n / 3;
    if (t % 3 != 1)
        return 0;
    if (t <= 1)
        return 0;
    uint64_t k = (uint64_t)t;
    for (uint64_t d = 2; d <= k / d; ++d)
    {
        if (k % d == 0)
        {
            while (k % d == 0)
                k /= d;
            return k == 1;   /* all factors are the same prime */
        }
    }
    return 1;               /* k is prime itself */
}
