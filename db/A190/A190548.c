/*
 * A190548  Positions of 3 in A190544.
 * https://oeis.org/A190548
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(4*m*sqrt(2)) - 4*floor(m*sqrt(2))
 *            = 3, i.e. floor(sqrt(32*m^2)) mod 4 = 3 (search)
 * Range:     u8 n <= 1, u16 n <= 11, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    seq_t cnt = 0;
    seq_t m = 0;
    seq_t target = (seq_t)n;
    while (cnt < target)
    {
        m++;
        seq_t t = (seq_t)32 * m * m;
        seq_t r = isqrt_seq(t);
        if ((r & 3) == 3)
            cnt++;
    }
    return m;
}
