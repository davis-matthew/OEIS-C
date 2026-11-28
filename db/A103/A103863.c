/*
 * A103863  Hamming distance between n and A102370(n) (in binary).
 * https://oeis.org/A103863
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = HammingDistance(n, A102370(n)) = popcount(n XOR
 *            A102370(n)), where A102370(n) = n + Sum_{k>=1, n+k == 0 (mod
 *            2^k)} 2^k
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A103863_A102370_a(idx_t n)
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
    seq_t x = A103863_A102370_a(n) ^ (seq_t)n;
    seq_t count = 0;
    while (x > 0)
    {
        if ((x & 1) != 0)
            count++;
        x >>= 1;
    }
    return count;
}
