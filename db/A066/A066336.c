/*
 * A066336  Decimal equivalent of A066334.
 * https://oeis.org/A066336
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, base
 * Formula:   a(n) = 16*floor(n/16) + p(n mod 16), where p(r) = r for r =
 *            0..7, p(8) = 14, p(9) = 15, and a(n) = -1 if n mod 16 > 9. This
 *            is the value of the binary string in A066334 (low-bit weights
 *            1,2,4,2)
 * Range:     i8 n <= 86, i16 n <= 86, i32 n <= 86, i64 n <= 86, i128 n <= 86,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    static const int low_pat[10] = {0, 1, 2, 3, 4, 5, 6, 7, 14, 15};
    idx_t low = n & 15;
    if (low > 9) return (seq_t)-1;
    seq_t high = (seq_t)(n >> 4);
    return high * 16 + (seq_t)low_pat[low];
}
