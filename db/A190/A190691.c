/*
 * A190691  Positions of 2 in A190688.
 * https://oeis.org/A190691
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th term equal to 2 in A190688, where
 *            A190688(k) = floor((3k+2)*sqrt(3)) - 3*floor(k*sqrt(3)) - 3.
 *            Computed by a linear scan
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A190688_a(seq_t n)
{
    seq_t k1   = (seq_t)3 * n + 2;
    seq_t s1   = isqrt_seq((seq_t)3 * (k1 * k1));
    seq_t s2   = isqrt_seq((seq_t)3 * (n * n));
    return s1 - 3 * s2 - 3;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        k++;
        seq_t v = A190688_a((seq_t)k);
        if (v == 2) count++;
    }
    return (seq_t)k;
}
