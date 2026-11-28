/*
 * A188085  Positions of 1 in A188083; complement of A188084.
 * https://oeis.org/A188085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188083, where A188083(m) =
 *            floor((m+2)*sqrt(3)) - floor(m*sqrt(3)) - 3; computed by a
 *            linear scan
 * Range:     u8 n <= 3, u16 n <= 67, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A188083_a(idx_t n)
{
    idx_t n2 = n + 2;
    seq_t x1 = (seq_t)3 * (seq_t)n2 * (seq_t)n2;
    seq_t t1 = isqrt_seq(x1);
    seq_t x2 = (seq_t)3 * (seq_t)n * (seq_t)n;
    seq_t t2 = isqrt_seq(x2);
    return t1 - t2 - 3;
}

seq_t a(idx_t n)
{
    idx_t m = 0;
    idx_t cnt = 0;
    while (cnt < n)
    {
        m++;
        if (A188083_a(m) == 1)
            cnt++;
    }
    return (seq_t)m;
}
