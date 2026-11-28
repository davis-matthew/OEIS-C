/*
 * A187486  Distance between first and second positions of A181762(n).
 * https://oeis.org/A187486
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 5n+10 if n is odd; for even n with v = n/2, a(n) =
 *            (5n+10)/6 if v >= 8 and v mod 6 = 2, else 0. (Position
 *            difference between the two occurrences of a value in A181762(n)
 *            = n/2 for even n, 3n+5 for odd n.)
 * Range:     u8 n <= 50, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    seq_t sn = (seq_t)n;
    if ((n & 1) == 1) {
        return sn * 5 + 10;
    }
    seq_t v = sn / 2;
    if (v >= 8 && (v % 6) == 2) {
        return (sn * 5 + 10) / 6;
    }
    return 0;
}
