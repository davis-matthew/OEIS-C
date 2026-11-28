/*
 * A144302  Odd members of A049445.
 * https://oeis.org/A144302
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd k such that popcount(k) divides k (sequential
 *            search over odd k)
 * Range:     u8 n <= 9, u16 n <= 1855, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 3905
 * Validated: full, timeout, 3905 terms through n = 3905 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A144302_popcount(seq_t x)
{
    unsigned c = 0;
    while (x != 0)
    {
        c += (unsigned)(x & 1);
        x >>= 1;
    }
    return c;
}

seq_t a(idx_t n)
{
    idx_t found = 0;
    seq_t k = 1;
    while (1)
    {
        unsigned pc = A144302_popcount(k);
        if (pc != 0 && (pc & 1) && (k % pc) == 0)
        {
            ++found;
            if (found == n)
                return k;
        }
        k += 2;
    }
}
