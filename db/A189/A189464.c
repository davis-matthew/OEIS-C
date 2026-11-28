/*
 * A189464  Positions of 0 in A189463.
 * https://oeis.org/A189464
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(3*m*sqrt(5)) - 3*floor(m*sqrt(5))
 *            = 0; found by linear search
 * Range:     u8 n <= 1, u16 n <= 13, u32 n <= 3258, u64 n <= 5000,
 *            u128 n <= 5000, big n <= 4342
 * Validated: full, timeout, 4342 terms through n = 4342 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        seq_t mm = (seq_t)m;
        seq_t sq = mm * mm;
        seq_t r1 = isqrt_seq(5 * sq);
        seq_t r2 = isqrt_seq(45 * sq);
        if (r2 == 3 * r1)
            count++;
    }
    return (seq_t)m;
}
