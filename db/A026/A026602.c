/*
 * A026602  Numbers k such that A026600(k) = 2.
 * https://oeis.org/A026602
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*(n-1) + r + 1, where r = (1 - s3(n-1)) mod 3 and s3 is
 *            the base-3 digit sum; each block {3q,3q+1,3q+2} holds exactly
 *            one m with s3(m) = 1 mod 3, and a(n) = m+1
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
    idx_t q = n - 1;
    idx_t t = q;
    unsigned s = 0;
    while (t != 0) {
        s = (s + (unsigned)(t % 3)) % 3;
        t /= 3;
    }
    unsigned r = (1u + 3u - s) % 3u;
    return (seq_t)q * 3 + (seq_t)r + 1;
}
