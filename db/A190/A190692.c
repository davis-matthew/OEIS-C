/*
 * A190692  Positions of 3 in A190688.
 * https://oeis.org/A190692
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190688(k) = 3, where A190688(k) =
 *            floor((3k+2)*sqrt(3)) - 3*floor(k*sqrt(3)) - 3; computed by a
 *            linear search
 * Range:     u8 none, u16 n <= 7, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static int A190692_is3(seq_t m)
{
    seq_t k1 = (seq_t)3 * m + 2;
    seq_t s1 = isqrt_seq((seq_t)3 * k1 * k1);
    seq_t s2 = isqrt_seq((seq_t)3 * m * m);
    return s1 == (seq_t)3 * s2 + 6;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    seq_t m = 0;
    while (cnt < n) {
        m++;
        if (A190692_is3(m)) cnt++;
    }
    return m;
}
