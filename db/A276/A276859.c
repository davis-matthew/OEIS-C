/*
 * A276859  First differences of the Beatty sequence A022843 for e.
 * https://oeis.org/A276859
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(n e) - floor((n-1) e) = 2 + B(n) - B(n-1), B(m) =
 *            floor(m (e-2)) exact from a convergent with denominator near 2^64
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

/* floor(m e) = 2m + B(m), B(m) = floor(m (e-2)) exact from a convergent; the
   old rational 271828/100000 drifted at n = 1001 */
static uint64_t A276859_B(uint64_t m)
{
    return beatty_u64(m, 1516595832860057669ULL, 2111421691000680031ULL, 1);
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 0) return (seq_t)0;
    return (seq_t)(2 + A276859_B(m) - A276859_B(m - 1));
}
