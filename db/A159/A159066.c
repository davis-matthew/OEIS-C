/*
 * A159066  A102370(n) modulo 7 .
 * https://oeis.org/A159066
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = ( n + Sum_{k>=1, n+k == 0 (mod 2^k)} 2^k ) mod 7, i.e.
 *            A102370(n) mod 7
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned r = (unsigned)(n % 7);
    static const unsigned p2[3] = {1, 2, 4}; /* 2^k mod 7 by k mod 3 */
    for (unsigned k = 1; k <= 100; ++k)
    {
        unsigned __int128 pw = ((unsigned __int128)1) << k;
        unsigned __int128 s = (unsigned __int128)n + k;
        if (s % pw == 0)
            r += p2[k % 3];
    }
    return (seq_t)(r % 7);
}
