/*
 * A158461  A102370(n) mod 3 .
 * https://oeis.org/A158461
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = A102370(n) mod 3, where A102370(n) = n + Sum_{k>=1, n+k
 *            == 0 (mod 2^k)} 2^k; the sum is reduced mod 3 using 2^k mod 3 =
 *            1 for even k and 2 for odd k
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 100 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned r = (unsigned)(n % 3);
    for (unsigned k = 1; k < 120; ++k)
    {
        unsigned __int128 pow = ((unsigned __int128)1) << k;
        unsigned __int128 sum = (unsigned __int128)n + k;
        if ((sum % pow) == 0)
            r += (k & 1) ? 2u : 1u;
    }
    return (seq_t)(r % 3);
}
