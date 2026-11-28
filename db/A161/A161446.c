/*
 * A161446  Numbers n such that A160700(n) = 6.
 * https://oeis.org/A161446
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 16*(n-1) + (6 XOR A160700(n-1)), where A160700(m) is the
 *            XOR of the hexadecimal digits of m. Each block of 16 consecutive
 *            integers contains exactly one number with hex-digit XOR equal to
 *            6
 * Range:     u8 n <= 16, u16 n <= 4096, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t q = n - 1;
    unsigned x = 0;
    idx_t t = q;
    while (t > 0) {
        x ^= (unsigned)(t & 15);
        t >>= 4;
    }
    seq_t res = (seq_t)q * 16 + (seq_t)(x ^ 6u);
    return res;
}
