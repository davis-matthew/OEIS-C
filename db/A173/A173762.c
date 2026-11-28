/*
 * A173762  Partial sums of A000133.
 * https://oeis.org/A173762
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i=1..n} A000133(i), A000133(i) = 2^(2^i-i-1) +
 *            (2^i-1)*2^(2^(i-1)-i)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   pow2_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/pow2_u64.h"

static seq_t A000133_a(idx_t n)
{
    uint64_t e = (uint64_t)1 << n;      /* 2^n */
    seq_t t1 = pow2_u64(e - n - 1);
    seq_t t2 = (pow2_u64(n) - 1) * pow2_u64(e / 2 - n);
    return t1 + t2;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t i;
    for (i = 1; i <= n; i++) {
        s += A000133_a(i);
    }
    return s;
}
