/*
 * A319650  a(n) = A073138(n) - n.
 * https://oeis.org/A319650
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A073138(n) - n, where A073138(n) = 2^L - 2^(L-w), L =
 *            bitlength(n), w = popcount(n); a(0) = 0
 * Range:     u8 n <= 514, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A319650_popcnt(idx_t x)
{
    unsigned c = 0;
    while (x)
    {
        x &= x - 1;
        ++c;
    }
    return c;
}

static unsigned A319650_bitlen(idx_t x)
{
    unsigned l = 0;
    while (x)
    {
        x >>= 1;
        ++l;
    }
    return l;
}

static seq_t A073138_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    unsigned d = A319650_bitlen(n);
    unsigned ones = A319650_popcnt(n);
    unsigned zeros = d - ones;
    seq_t high = ((seq_t)1) << d;
    seq_t low = ((seq_t)1) << zeros;
    return high - low;
}

seq_t a(idx_t n)
{
    return A073138_a(n) - (seq_t)n;
}
