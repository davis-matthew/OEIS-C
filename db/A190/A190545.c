/*
 * A190545  Positions of 0 in A190544.
 * https://oeis.org/A190545
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th m >= 1 with A190544(m) = 0, where A190544(m) =
 *            floor(4*m*sqrt(2)) - 4*floor(m*sqrt(2)); found by a linear scan
 * Range:     u8 none, u16 n <= 11, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A190544_val(idx_t m)
{
    seq_t N = (seq_t)m;
    seq_t f1 = isqrt_seq((seq_t)2 * N * N);
    seq_t f4 = isqrt_seq((seq_t)32 * N * N);
    return f4 - (seq_t)4 * f1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        if (A190544_val(m) == 0)
            count++;
    }
    return (seq_t)m;
}
