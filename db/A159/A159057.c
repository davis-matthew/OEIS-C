/*
 * A159057  a(n) = A102370(n) mod 10.
 * https://oeis.org/A159057
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = A102370(n) mod 10, where A102370(n) = n + Sum_{k>=1, n+k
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
    uint64_t r = (uint64_t)(n % 10);
    uint64_t p = 1; /* 2^k mod 10 */
    for (unsigned k = 1; k < 64; ++k)
    {
        p = (p * 2) % 10;
        unsigned __int128 s = (unsigned __int128)n + k;
        unsigned __int128 m = ((unsigned __int128)1 << k);
        if ((s % m) == 0)
            r = (r + p) % 10;
    }
    return (seq_t)r;
}
