/*
 * A053390  a(n) = A053398(10, n).
 * https://oeis.org/A053390
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A053398(10,n) = position of the least significant 0 bit
 *            of (9 OR (n-1)), counting from 0 at the lowest bit; the least
 *            significant 0 bit position equals the number of trailing 1 bits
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
    idx_t v = (idx_t)9 | (n - 1);
    unsigned pos = 0;
    while (v & 1) {
        v >>= 1;
        ++pos;
    }
    return (seq_t)pos;
}
