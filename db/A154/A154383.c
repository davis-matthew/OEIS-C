/*
 * A154383  Powers of 4 at even indices, two times powers of 4 at odd indices.
 * https://oeis.org/A154383
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 1, a(1) = 0; a(n) = 2^n for even n >= 2, 2^(n-2) for odd n >= 3
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 63, u128 n <= 127,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if (n == 1) return 0;
    seq_t v = 1;
    for (idx_t i = 0; i < ((n & 1) ? n - 2 : n); i++) v *= (seq_t)2;
    return v;
}
