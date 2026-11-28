/*
 * A159067  A102370(n) modulo 9 .
 * https://oeis.org/A159067
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = A102370(n) mod 9, where A102370(n) = n + Sum_{k>=1, n+k
 *            == 0 (mod 2^k)} 2^k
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
    unsigned r = (unsigned)(n % 9);
    for (unsigned k = 1; k < 64; ++k)
    {
        unsigned __int128 pw = (unsigned __int128)1 << k;
        unsigned __int128 s = (unsigned __int128)n + k;
        if ((s % pw) == 0)
        {
            unsigned p = 1;
            for (unsigned j = 0; j < k; ++j) p = (p * 2) % 9;
            r = (r + p) % 9;
        }
    }
    return (seq_t)r;
}
