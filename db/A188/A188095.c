/*
 * A188095  Positions of 1 in A188093; complement of A188094.
 * https://oeis.org/A188095
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor((k+6)*sqrt(3)) - floor(k*sqrt(3))
 *            - 10 = 1 (search; floor(k*sqrt(3)) = isqrt(3k^2))
 * Range:     u8 n <= 1, u16 n <= 55, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A188095_fl(seq_t k)
{
    return isqrt_seq(k * k * (seq_t)3);
}

seq_t a(idx_t n)
{
    seq_t k = 0;
    idx_t count = 0;
    seq_t prev = A188095_fl((seq_t)7); /* unused init guard */
    (void)prev;
    while (count < n)
    {
        k++;
        seq_t v = A188095_fl(k + (seq_t)6) - A188095_fl(k) - (seq_t)10;
        if (v == (seq_t)1)
            count++;
    }
    return k;
}
