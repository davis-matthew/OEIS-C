/*
 * A117630  Complement of A056576.
 * https://oeis.org/A117630
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(n log(3)/log(3/2)) = 2n + floor(n frac(log 3 /
 *            log 1.5)), the floor exact from a convergent with denominator
 *            near 2^64 (the old 15-digit constant drifted at n = 4847)
 * Range:     u8 n <= 94, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    return (seq_t)2 * (seq_t)n + (seq_t)beatty_u64(m, 11390344415864370473ULL, 16053788790546801480ULL, 1);
}
