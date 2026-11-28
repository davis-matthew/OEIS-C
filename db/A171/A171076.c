/*
 * A171076  Total number of balls in room in variant of the tennis ball
 *          problem (cf. A171074).
 * https://oeis.org/A171076
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A051133(n) - A090288(n-1) = binomial(2n,n)*n*(2n+1)/2 -
 *            (2n^2+2n-2) for n >= 2; a(1) = 2
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    if (n == 1)
        return 2;
    seq_t nn = (seq_t)n;
    seq_t bin = binomial(n << 1, n);
    seq_t res = (bin / 2) * nn;
    res = res * (nn * 2 + 1);
    seq_t sub = nn * nn * 2 + nn * 2 - 2;
    return res - sub;
}
