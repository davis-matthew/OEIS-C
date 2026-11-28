/*
 * A059730  Third diagonal of A059922.
 * https://oeis.org/A059730
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,3), where T(m,k) = T(m-1,k-1)*T(m-1,k) + 1 with
 *            T(m,0) = T(m,m) = 1 (A059922 triangle); only columns 0..3 are
 *            tracked
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 8, u64 n <= 10, u128 n <= 13,
 *            big any n
 * Validated: full, pass, 26 terms through n = 28 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t r0 = 1, r1 = 3, r2 = 3, r3 = 1; /* row 3 */
    for (idx_t m = 4; m <= n; ++m)
    {
        seq_t n1 = r0 * r1 + 1;
        seq_t n2 = r1 * r2 + 1;
        seq_t n3 = r2 * r3 + 1;
        r1 = n1;
        r2 = n2;
        r3 = n3;
    }
    return r3;
}
