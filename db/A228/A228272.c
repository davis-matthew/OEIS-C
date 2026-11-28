/*
 * A228272  Volume of sphere (rounded down) with the diameter equal to n.
 * https://oeis.org/A228272
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(Pi n^3 / 6), the floor exact from a convergent of
 *            Pi/6 (exact while n^3 < 2^64)
 * Range:     u8 n <= 7, u16 n <= 50, u32 n <= 2016, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n * (uint64_t)n * (uint64_t)n;
    return (seq_t)beatty_u64(m, 2646693125139304345ULL, 5054811524559079242ULL, 1);
}
