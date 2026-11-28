/*
 * A030307  (# 1's)-(# 0's) in first n terms of A030302.
 * https://oeis.org/A030307
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (#1's) - (#0's) in first n bits of A030302 = 2*ones(n) -
 *            n, where ones(n) counts the 1 bits of the binary Champernowne
 *            string; computed by skipping whole bit-length blocks, then
 *            summing popcounts of the remaining numbers
 * Range:     u8 n <= 1793, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A030307_pop(uint64_t x)
{
    unsigned c = 0;
    while (x) {
        c += (unsigned)(x & 1);
        x >>= 1;
    }
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t rem = (uint64_t)n;
    uint64_t ones = 0;
    unsigned L;
    for (L = 1; L < 63; ++L) {
        uint64_t count = (uint64_t)1 << (L - 1);
        uint64_t bits = (uint64_t)L * count;
        if (rem >= bits) {
            uint64_t blk;
            if (L == 1) blk = 1;
            else blk = count + (uint64_t)(L - 1) * (count / 2);
            ones += blk;
            rem -= bits;
        } else {
            uint64_t full = rem / L;
            unsigned r = (unsigned)(rem % L);
            uint64_t start = count;
            uint64_t i;
            for (i = 0; i < full; ++i) ones += A030307_pop(start + i);
            if (r) {
                uint64_t k = start + full;
                ones += A030307_pop(k >> (L - r));
            }
            break;
        }
    }
    /* ones >= zeros, so 2*ones - n is nonnegative */
    return (seq_t)(2 * ones - (uint64_t)n);
}
