/*
 * A030323  Number of 1's minus number of 0's in first n terms of A030317.
 * https://oeis.org/A030323
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = (number of 1's) - (number of 0's) among the first n bits
 *            of A030317, where A030317 is the concatenation of the binary
 *            expansions of the odd numbers 1, 3, 5,
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A030323_pop(idx_t x)
{
    unsigned c = 0;
    while (x)
    {
        c += (unsigned)(x & 1);
        x >>= 1;
    }
    return c;
}

static unsigned A030323_len(idx_t x)
{
    unsigned l = 0;
    while (x)
    {
        l++;
        x >>= 1;
    }
    return l;
}

seq_t a(idx_t n)
{
    idx_t ones = 0, zeros = 0;
    idx_t rem = n;
    idx_t odd = 1;
    while (rem > 0)
    {
        unsigned bl = A030323_len(odd);
        if (rem >= bl)
        {
            unsigned p = A030323_pop(odd);
            ones += p;
            zeros += bl - p;
            rem -= bl;
        }
        else
        {
            idx_t v = odd >> (bl - (unsigned)rem);
            unsigned p = A030323_pop(v);
            ones += p;
            zeros += (unsigned)rem - p;
            rem = 0;
        }
        odd += 2;
    }
    return (seq_t)ones - (seq_t)zeros;
}
