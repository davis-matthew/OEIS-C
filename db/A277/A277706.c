/*
 * A277706  Positions of nonsquares in A277699.
 * https://oeis.org/A277706
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k >= 1 such that A277699(k) is not a perfect square;
 *            found by a linear scan
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 462, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 9522
 * Validated: full, timeout, 9522 terms through n = 9522 (2026-11-26)
 * Helpers:   is_square
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/is_square.h"

static seq_t A277699_a(idx_t n)
{
    seq_t nt = (seq_t)n;
    seq_t low = (seq_t)(n & (~n + 1));
    seq_t r = nt ^ ((nt - low) << 1);
    seq_t result = 0;
    idx_t j = n;
    while (j) {
        if (j & 1)
            result ^= r;
        r <<= 1;
        j >>= 1;
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        if (!is_square(A277699_a(m)))
            count++;
    }
    return (seq_t)m;
}
