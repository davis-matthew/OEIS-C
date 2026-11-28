/*
 * A143420  Row sums of triangle A373101.
 * https://oeis.org/A143420
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n-1} (C(n,k)^3 - C(n,k))/6, for n >= 2
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n < 2) return (seq_t)0;
    seq_t total = 0;
    seq_t c = 1; /* C(n,0) */
    for (idx_t k = 1; k < n; ++k) {
        c = c * (seq_t)(n - k + 1);
        c = c / (seq_t)k;
        seq_t x = c - 1, y = c, z = c + 1;
        if (x % 3 == 0) x = x / 3;
        else if (y % 3 == 0) y = y / 3;
        else z = z / 3;
        if (x % 2 == 0) x = x / 2;
        else if (y % 2 == 0) y = y / 2;
        else z = z / 2;
        total += x * y * z;
    }
    return total;
}
