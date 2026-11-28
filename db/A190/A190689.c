/*
 * A190689  Positions of 0 in A190688.
 * https://oeis.org/A190689
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190688(m) = 0, where A190688(m) =
 *            floor((3m+2)*sqrt(3)) - 3*floor(m*sqrt(3)) - floor(2*sqrt(3));
 *            found by linear search
 * Range:     u8 none, u16 n <= 9, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static int A190689_is_zero(seq_t m)
{
    seq_t k1 = (seq_t)3 * m + 2;
    seq_t s1 = isqrt_seq((seq_t)3 * k1 * k1);
    seq_t s2 = isqrt_seq((seq_t)3 * m * m);
    return s1 == (seq_t)3 * s2 + 3;
}

seq_t a(idx_t n)
{
    seq_t m = 0;
    idx_t count = 0;
    while (count < n) {
        m++;
        if (A190689_is_zero(m)) count++;
    }
    return m;
}
