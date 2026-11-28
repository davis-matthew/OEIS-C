/*
 * A048714  3rd column of Family 1 "90 x 150 array": generations 0 .. n of
 *          Rule 150 starting from seed pattern 17.
 * https://oeis.org/A048714
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = integer value of (1 + x + x^2)^n * (1 + x^4) over GF(2),
 *            i.e. SHIFTXORADJ(A048712)
 * Range:     u8 n <= 1, u16 n <= 5, u32 n <= 13, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t p = 1;
    for (idx_t i = 0; i < n; ++i) {
        p = p ^ (p << 1) ^ (p << 2);
    }
    return p ^ (p << 4);
}
