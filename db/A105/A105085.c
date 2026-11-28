/*
 * A105085  Write the terms of A102370 in base 2, read by upward-sloping
 *          diagonals and convert to base 10.
 * https://oeis.org/A105085
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(2n) = 2*A102370(n+1), a(2n+1) = a(2n) + 1, with A102370(m) = m
 *            + Sum_{k>=1, m+k == 0 (mod 2^k)} 2^k
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A102370_a(idx_t n)
{
    seq_t result = (seq_t)n;
    for (uint64_t k = 1; k < 64; ++k)
    {
        uint64_t pw = 1ULL << k;
        unsigned __int128 sum = (unsigned __int128)n + k;
        if ((sum % pw) == 0)
            result += (seq_t)pw;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = (seq_t)2 * A102370_a(n / 2 + 1);
    if (n & 1)
        v += 1;
    return v;
}
