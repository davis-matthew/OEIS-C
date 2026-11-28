/*
 * A065272  A065270 conjugated with A059893, inverse of A065271.
 * https://oeis.org/A065272
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A059893(A065270(A059893(n)))
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   bit_length
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/bit_length.h"

static seq_t A059893_rev(seq_t x)
{
    unsigned len = bit_length(x);
    if (len <= 1)
        return x;
    unsigned m = len - 1;
    seq_t prefix = (seq_t)1 << m;
    seq_t r = x ^ prefix;
    seq_t rev = 0;
    for (unsigned i = 0; i < m; ++i) {
        if ((r >> i) & 1)
            rev |= (seq_t)1 << (m - 1 - i);
    }
    return prefix | rev;
}

static seq_t A065270_f(seq_t m)
{
    if (m == 1)
        return (seq_t)1;

    unsigned len = bit_length(m);
    bool second_bit = (((m >> (len - 2)) & 1) != 0);

    if (!second_bit)
        return (m << 1) | 1;
    if ((m & 1) == 0)
        return m >> 1;
    unsigned k = len - 2;
    seq_t mask = ((seq_t)1 << k) - 1;
    seq_t s = m & mask;
    seq_t comp_s = mask ^ s;
    return ((seq_t)2 << k) | comp_s;
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    if (m == 0)
        return (seq_t)0;
    return A059893_rev(A065270_f(A059893_rev(m)));
}
