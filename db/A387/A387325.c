/*
 * A387325  Self-inverse permutation of the nonnegative integers, by swapping
 *          and converting the head and tail parts of n in binary and using
 *          the rightmost 0-bit as their separator.
 * https://oeis.org/A387325
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = p * 2^(h+1) + 2^h - 1, p = number of trailing 1-bits of n, h = n >> (p+1); the
 *            powers of 2 are formed by doubling (exact mod 2^w)
 * Range:     u8 n <= 17, u16 n <= 33, u32 n <= 65, u64 n <= 129,
 *            u128 n <= 257, big any n
 * Validated: full, pass, 601 terms through n = 600 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n, p = 0;
    while (t & 1) { p++; t >>= 1; }
    uint64_t h = t >> 1;
    seq_t pw = 1;
    for (uint64_t i = 0; i < h; i++) pw *= 2;
    return (seq_t)p * pw * 2 + pw - 1;
}
