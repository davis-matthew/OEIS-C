/*
 * A300839  Permutation of nonnegative integers: a(n) = A006068(A057300(n)).
 * https://oeis.org/A300839
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A006068(A057300(n)); A057300 swaps adjacent bit pairs
 *            (base-4 digits 1<->2), A006068 is the inverse Gray code n XOR
 *            n/2 XOR n/4
 * Range:     u8 n <= 255, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A057300_a(idx_t n)
{
    seq_t result = 0;
    seq_t place = 1;
    while (n > 0) {
        unsigned d = (unsigned)(n & 3);
        if (d == 1) d = 2;
        else if (d == 2) d = 1;
        result += place * (seq_t)d;
        place *= 4;
        n >>= 2;
    }
    return result;
}

static seq_t A006068_a(seq_t n)
{
    seq_t result = n;
    seq_t shifted = n;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A006068_a(A057300_a(n));
}
