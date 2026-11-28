/*
 * A053387  A053398(7, n).
 * https://oeis.org/A053387
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A053398(7,n) = position of the least significant zero bit
 *            of (6 OR (n-1)), i.e. number of trailing 1-bits of 6|(n-1)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t v = (idx_t)6 | (n - 1);
    seq_t pos = 0;
    while (v & 1) {
        v >>= 1;
        ++pos;
    }
    return pos;
}
