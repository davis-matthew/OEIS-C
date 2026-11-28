/*
 * A026603  Numbers k such that A026600(k) = 3.
 * https://oeis.org/A026603
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*(n-1) + ((2 - s(n-1)) mod 3) + 1, where s(j) is the
 *            base-3 digit sum of j (k is a term iff s(k-1) == 2 mod 3,
 *            exactly one per block of 3)
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t j = n - 1;
    idx_t m = j;
    unsigned s = 0;
    while (m != 0) {
        s += (unsigned)(m % 3);
        m /= 3;
    }
    s %= 3;
    unsigned r = (2 + 3 - s) % 3;
    return (seq_t)j * 3 + (seq_t)r + 1;
}
