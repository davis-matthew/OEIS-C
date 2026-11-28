/*
 * A371690  Main diagonal of A347283: parity of the n-th term in the
 *          trajectory of n under the A006370 map.
 * https://oeis.org/A371690
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A347272(n-1) mod 2, where A347272(m) = f^m(m+1) and f is
 *            the Collatz map (A006370): f(x) = x/2 if x even, else 3x+1
 * Range:     u8 n <= 26, u16 n <= 702, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    for (idx_t i = 0; i + 1 < n; ++i) {
        if ((x & 1) == 0)
            x = x / 2;
        else
            x = x * 3 + 1;
    }
    return x & 1;
}
