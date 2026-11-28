/*
 * A220190  Decimal expansion of the absolute abnormal number derived from
 *          A220189.
 * https://oeis.org/A220190
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th decimal digit of Product_{n>=2} (1 - 1/A220189(n)),
 *            where A220189 = 4, 9, 64, 5^16, 6^(5^15), ... The first four
 *            factors give exactly 21/32 * (1 - 5^-16) = X / 10^16 with X =
 *            43008*(5^16 - 1), a terminating decimal. The remaining factors
 *            (1 - 6^-(5^15)) * ... subtract a positive amoun...
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    const uint64_t P = 152587890625ULL;          /* 5^16 = A220189(5) */
    uint64_t X = 43008ULL * (P - 1);             /* 21/32*(1-1/P) * 10^16 */
    uint64_t Y = X - 1;                          /* tail product is just below */
    if (n > 16)
        return (seq_t)9;
    uint64_t v = Y;
    for (idx_t i = n; i < 16; ++i)
        v /= 10;
    return (seq_t)(v % 10);
}
