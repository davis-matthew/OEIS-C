/*
 * A163236  Inverse permutation to A163235.
 * https://oeis.org/A163236
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001477bi(A006068(A059906(n)), A006068(A059905(n))),
 *            where bi(x,y) = (((x+y)^2)+x+(3y))/2
 * Range:     u8 n <= 95, u16 n <= 4095, u32 n <= 4095, u64 n <= 4095,
 *            u128 n <= 4095, big any n
 * Validated: full, pass, 4096 terms through n = 4095 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Inverse Gray code: n XOR n/2 XOR n/4 ... */
static seq_t A163236_gray_inv(seq_t v)
{
    seq_t result = v;
    seq_t shifted = v;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

/* Collect bits of n at positions of given parity (0 = even, 1 = odd) into a compact number */
static seq_t A163236_compress(idx_t n, int parity)
{
    seq_t res = 0;
    int k = 0;
    for (int pos = parity; pos < 64; pos += 2, k++) {
        if ((n >> pos) == 0) break;
        if ((n >> pos) & 1ULL)
            res |= ((seq_t)1 << k);
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t x = A163236_gray_inv(A163236_compress(n, 1)); /* A006068(A059906(n)) */
    seq_t y = A163236_gray_inv(A163236_compress(n, 0)); /* A006068(A059905(n)) */
    seq_t s = x + y;
    return (s * s + x + (seq_t)3 * y) / 2;
}
