/*
 * A144481  a(n) = A078371(n-1) mod 9.
 * https://oeis.org/A144481
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A078371(n-1) mod 9 = ((2*n+3)*(2*n-1)) mod 9, period 9
 * Range:     u8 n <= 36, u16 n <= 36, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t r = (uint64_t)(n % 9);
    uint64_t x = (2 * r + 3) % 9;
    uint64_t y = (2 * r + 8) % 9; /* 2n-1 mod 9 */
    return (seq_t)((x * y) % 9);
}
