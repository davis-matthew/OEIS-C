/*
 * A189930  b(n) = n + [n*r/s] + [n*t/s]; r=1, s=sin(2*Pi/5), t=cos(2*Pi/5).
 * https://oeis.org/A189930
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   b(n) = n + floor(n*csc(2*Pi/5)) + floor(n*cot(2*Pi/5)) = 2n +
 *            floor(n*(csc(2*Pi/5)-1)) + floor(n*cot(2*Pi/5)), each floor taken
 *            exactly from a convergent with denominator near 2^64
 * Range:     u8 n <= 107, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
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
    /* csc(2 Pi/5) - 1 ~ 536996955951219788 / 10434779372631738545 (it is larger) */
    uint64_t fc = beatty_u64(m, 536996955951219788ULL, 10434779372631738545ULL, 1);
    /* cot(2 Pi/5) ~ 1516787490999997364 / 4668191890444049723 (it is smaller) */
    uint64_t ft = beatty_u64(m, 1516787490999997364ULL, 4668191890444049723ULL, 0);
    return (seq_t)2 * (seq_t)n + (seq_t)fc + (seq_t)ft;
}
