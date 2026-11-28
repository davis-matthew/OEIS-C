/*
 * A190690  Positions of 1 in A190688.
 * https://oeis.org/A190690
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A190688, where A190688(k) =
 *            floor((3k+2)*sqrt(3)) - 3*floor(k*sqrt(3)) - 3; found by
 *            scanning k = 1, 2,
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A190688_a(idx_t n)
{
    seq_t k1    = (seq_t)3 * n + 2;
    seq_t k1sq  = k1 * k1;
    seq_t s1    = isqrt_seq((seq_t)3 * k1sq);

    seq_t n_sq  = (seq_t)n * (seq_t)n;
    seq_t s2    = isqrt_seq((seq_t)3 * n_sq);

    seq_t result = s1 - 3 * s2 - 3;
    return result;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        k++;
        if (A190688_a(k) == 1) count++;
    }
    return (seq_t)k;
}
