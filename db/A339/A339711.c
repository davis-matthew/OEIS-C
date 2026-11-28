/*
 * A339711  a(n) = A178901(n)/n.
 * https://oeis.org/A339711
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A178901(n)/n, where A178901(1) = 2 and A178901(n) =
 *            2*A178901(n-1) - (2*A178901(n-1) mod n) for n > 1
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t b = (seq_t)2;
    for (idx_t i = 2; i <= n; ++i) {
        seq_t m = b * (seq_t)2;
        b = m - m % (seq_t)i;
    }
    return b / (seq_t)n;
}
