/*
 * A065271  A065269 conjugated with A059893, inverse of A065272.
 * https://oeis.org/A065271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A059893(A065269(A059893(n)))
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   bit_length
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/bit_length.h"

static seq_t A059893_s(seq_t n)
{
    if (n == 0)
        return (seq_t)0;
    unsigned m = bit_length(n) - 1;
    seq_t rev = 0;
    for (unsigned i = 0; i < m; ++i) {
        if (((n >> i) & 1) != 0)
            rev |= ((seq_t)1 << (m - 1 - i));
    }
    return ((seq_t)1 << m) | rev;
}

static seq_t A065269_s(seq_t n)
{
    if (n == 1)
        return (seq_t)1;
    unsigned len = bit_length(n);
    bool second_bit = ((n >> (len - 2)) & 1) != 0;
    if (second_bit)
        return n << 1;
    if ((n & 1) != 0)
        return n >> 1;
    unsigned k = len - 2;
    seq_t mask = ((seq_t)1 << k) - 1;
    seq_t s = n & mask;
    seq_t comp_s = mask ^ s;
    return ((seq_t)3 << k) | comp_s;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    return A059893_s(A065269_s(A059893_s(x)));
}
