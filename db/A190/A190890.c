/*
 * A190890  Positions of 3 in A190886.
 * https://oeis.org/A190890
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (k>=1) with A190886(k) = 3, where A190886(k) =
 *            floor(sqrt(125*k^2)) - 5*floor(sqrt(5*k^2)); found by a linear
 *            scan
 * Range:     u8 none, u16 n <= 4, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static int A190886_is3(idx_t k)
{
    seq_t k2 = (seq_t)k * (seq_t)k;
    seq_t f5 = isqrt_seq((seq_t)5 * k2);
    seq_t f125 = isqrt_seq((seq_t)125 * k2);
    seq_t v = f125 - (seq_t)5 * f5;
    return v == (seq_t)3;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n)
    {
        k++;
        if (A190886_is3(k))
            count++;
    }
    return (seq_t)k;
}
