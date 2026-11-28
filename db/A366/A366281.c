/*
 * A366281  a(n) = largest exponent m for which a representation of the form
 *          A366275(n) = k^m exists (for some k). a(0) = 0 by convention.
 * https://oeis.org/A366281
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A365805(A057889(n)); A057889 reverses the bits of the odd
 *            part of n (keeping trailing zeros), and A365805(m) = gcd of the
 *            exponents in A163511(m), with the last prime's exponent
 *            increased by 1
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A366281_gcd(uint64_t x, uint64_t y)
{
    while (y) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static uint64_t A366281_rev(uint64_t n)
{
    if (n == 0) return 0;
    unsigned tz = 0;
    while (((n >> tz) & 1ULL) == 0ULL) ++tz;
    uint64_t m = n >> tz;
    uint64_t r = 0;
    while (m) {
        r = (r << 1) | (m & 1ULL);
        m >>= 1;
    }
    return r << tz;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    uint64_t tmp = A366281_rev((uint64_t)n);
    uint64_t g = 0;
    uint64_t prev = 0;
    uint64_t pos = 0;
    uint64_t last_exp = 0;

    while (tmp) {
        if (tmp & 1ULL) {
            uint64_t e = pos - prev;
            prev = pos + 1;
            last_exp = e;
            if (tmp >> 1) {
                g = A366281_gcd(g, e);
            }
        }
        ++pos;
        tmp >>= 1;
    }
    g = A366281_gcd(g, last_exp + 1);
    return (seq_t)g;
}
