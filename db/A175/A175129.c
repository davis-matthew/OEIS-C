/*
 * A175129  a(0)=1, a(1)=3; for n>=2, a(n) = 3^A042950(n-2).
 * https://oeis.org/A175129
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1, a(1)=3, a(2)=9, a(n) = 3^(3*2^(n-3)) = 27^(2^(n-3)) for
 *            n>=3 (since A042950(k)=3*2^(k-1) for k>=1)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    if (n == 1)
        return (seq_t)3;
    if (n == 2)
        return (seq_t)9;
    seq_t result = (seq_t)27;
    for (idx_t i = 3; i < n; ++i)
        result = result * result;
    return result;
}
