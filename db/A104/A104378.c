/*
 * A104378  First differences of A102370.
 * https://oeis.org/A104378
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = A102370(n+1) - A102370(n), where A102370(n) = n +
 *            Sum_{k>=1, n+k == 0 (mod 2^k)} 2^k
 * Range:     i8 n <= 97, i16 n <= 97, i32 n <= 97, i64 n <= 97, i128 n <= 97,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 97 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t result = 1;                 /* (n+1) - n */
    for (uint64_t k = 1; k < 64; ++k)
    {
        uint64_t pw = 1ULL << k;
        unsigned __int128 s0 = (unsigned __int128)n + k;
        unsigned __int128 s1 = s0 + 1;
        if ((s1 % pw) == 0)
            result += (seq_t)pw;
        if ((s0 % pw) == 0)
            result -= (seq_t)pw;
    }
    return result;
}
