/*
 * A152489  Finite rectangular array (24x4) used in A152490.
 * https://oeis.org/A152489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, nonn
 * Formula:   with r = floor((n-1)/4), c = (n-1) mod 4 (0-based row/column of
 *            the 24x4 array): a(n) = 0 if c=0; floor(r/12) mod 2 if c=1;
 *            floor(r/4) mod 3 if c=2; r mod 4 if c=3 (mixed-radix counter
 *            with radices 1,2,3,4, last column fastest)
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t r = m / 4;
    idx_t c = m % 4;
    idx_t v = 0;
    if (c == 1) v = (r / 12) % 2;
    else if (c == 2) v = (r / 4) % 3;
    else if (c == 3) v = r % 4;
    return (seq_t)v;
}
