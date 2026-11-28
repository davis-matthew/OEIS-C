/*
 * A188375  Positions of 0 in A188374; complement of A188376.
 * https://oeis.org/A188375
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + floor(sqrt(2)*(floor((n-1)/2)+1)), the n-th position
 *            of 0 in A188374 (complement of A188376)
 * Range:     u8 n <= 22, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    idx_t t = (n - 1) / 2 + 1;
    seq_t tt = (seq_t)t;
    seq_t m = isqrt_seq(tt * tt * 2);
    return (seq_t)n + m;
}
