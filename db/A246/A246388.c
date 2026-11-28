/*
 * A246388  Nonnegative integers k satisfying sin(k) >= 0 and sin(k+1) <= 0.
 * https://oeis.org/A246388
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor((2n+1) Pi) = 3(2n+1) + floor((2n+1)(Pi-3)), the floor
 *            exact from a convergent of Pi - 3
 * Range:     u8 n <= 40, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = 2 * (uint64_t)n + 1;
    return (seq_t)3 * (seq_t)m + (seq_t)beatty_u64(m, 119287362859764724ULL, 842468587426513207ULL, 1);
}
