/*
 * A280509  a(n) = A051064(A246200(n)); 3-adic valuation of A057889(3*n).
 * https://oeis.org/A280509
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = v_3(A057889(3*n)), where A057889 reverses the bits of the
 *            odd part and keeps the trailing zeros
 * Range:     u8 n <= 85, u16 n <= 10921, u32 n <= 10921, u64 n <= 10921,
 *            u128 n <= 10921, big any n
 * Validated: full, pass, 10921 terms through n = 10921 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n * 3;
    unsigned tz = 0;
    while ((m & 1) == 0) {
        m >>= 1;
        tz++;
    }
    seq_t rev = 0;
    while (m != 0) {
        rev = (rev << 1) | (m & 1);
        m >>= 1;
    }
    rev <<= tz;
    seq_t count = 0;
    while (rev % 3 == 0) {
        count++;
        rev /= 3;
    }
    return count;
}
