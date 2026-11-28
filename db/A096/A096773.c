/*
 * A096773  a(n) = 4*a(n-2) + 1 with a(1) = 0, a(2) = 3.
 * https://oeis.org/A096773
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(1) = 0, a(2) = 3, a(n) = 4 a(n-2) + 1 (additions/products: exact mod 2^w)
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 65, u128 n <= 129,
 *            big any n
 * Validated: full, pass, 3323 terms through n = 3323 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t v = (n & 1) ? (seq_t)0 : (seq_t)3;
    for (idx_t i = (n & 1) ? 1 : 2; i < n; i += 2) v = (seq_t)4 * v + (seq_t)1;
    return v;
}
