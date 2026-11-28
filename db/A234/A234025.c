/*
 * A234025  Permutation of nonnegative integers: a(n) = A054429(A193231(n)).
 * https://oeis.org/A234025
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A054429(A193231(n)); A193231 substitutes x+1 for x in the
 *            GF(2) polynomial coded by n; A054429 reverses each block [2^k,
 *            2^(k+1)-1]; a(0) = 0
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A054429_a(seq_t x)
{
    if (x == 0) return (seq_t)0;
    seq_t start = 1;
    seq_t t = x;
    while (t > 1) {
        t >>= 1;
        start <<= 1;
    }
    return start + start + start - 1 - x;
}

static seq_t A193231_a(idx_t n)
{
    seq_t res = 0;
    seq_t mask = 1;
    idx_t t = n;
    while (t) {
        if (t & 1)
            res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

seq_t a(idx_t n)
{
    return A054429_a(A193231_a(n));
}
