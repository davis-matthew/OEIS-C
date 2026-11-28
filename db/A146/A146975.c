/*
 * A146975  First quintisection of A061043: A061043(5n).
 * https://oeis.org/A146975
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, less
 * Formula:   a(n) = (k^2-1)/gcd(k^2-1, 25), where k = n+1 (a(n) =
 *            A061043(5(n+1)))
 * Range:     u8 n <= 9, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n + 1;
    seq_t num = k * k - 1;
    if (num % 25 == 0) return num / 25;
    if (num % 5 == 0) return num / 5;
    return num;
}
