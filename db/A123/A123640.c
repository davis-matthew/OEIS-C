/*
 * A123640  a(n) = A065120(n) modulo 2.
 * https://oeis.org/A123640
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A065120(n) mod 2, where A065120(n) = number of
 *            right-shifts m = floor(n/2^k), k >= 0, with m a power of 2 (m >=
 *            1); a(0) = 0
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned count = 0;
    for (idx_t m = n; m != 0; m >>= 1) {
        if ((m & (m - 1)) == 0)
            ++count;
    }
    return (seq_t)(count & 1u);
}
