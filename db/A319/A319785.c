/*
 * A319785  a(n) = A073138(n) + A038573(n).
 * https://oeis.org/A319785
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A073138(n) + A038573(n), where A073138(n) = 2^bitlen(n) -
 *            2^(bitlen(n)-popcount(n)) and A038573(n) = 2^popcount(n) - 1
 * Range:     u8 n <= 142, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A319785_popcnt(idx_t x)
{
    unsigned c = 0;
    while (x)
    {
        x &= x - 1;
        ++c;
    }
    return c;
}

static unsigned A319785_bitlen(idx_t x)
{
    unsigned l = 0;
    while (x)
    {
        x >>= 1;
        ++l;
    }
    return l;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    unsigned d = A319785_bitlen(n);
    unsigned ones = A319785_popcnt(n);
    unsigned zeros = d - ones;

    seq_t high = ((seq_t)1) << d;
    seq_t low = ((seq_t)1) << zeros;
    seq_t first = high - low;

    seq_t second = (((seq_t)1) << ones) - (seq_t)1;

    return first + second;
}
