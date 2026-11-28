/*
 * A159059  a(n) = A102370(n) modulo 5.
 * https://oeis.org/A159059
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = A102370(n) mod 5, where A102370(n) = n + Sum_{k>=1, n+k
 *            == 0 (mod 2^k)} 2^k
 * Range:     u8 n <= 101, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 102 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned r = (unsigned)(n % 5);
    unsigned p = 1; /* 2^k mod 5 */
    for (unsigned k = 1; k < 100; ++k)
    {
        p = (p * 2) % 5;
        unsigned __int128 pw = ((unsigned __int128)1) << k;
        if (((N + k) % pw) == 0)
            r = (r + p) % 5;
    }
    return (seq_t)r;
}
