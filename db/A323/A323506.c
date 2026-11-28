/*
 * A323506  a(n) = A323505(n) / A246660(n).
 * https://oeis.org/A323506
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A323505(n)/A246660(n); a(0) = 1, a(2n) = 2*a(n) for n >
 *            0, and for odd n with x = n+1, v = A007814(x), f = [x is a power
 *            of 2]: a(n) = a((n-1)/2) * (v+2-f) / v
 * Range:     u8 n <= 68, u16 n <= 5460, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A323506_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t num = (seq_t)1;
    seq_t den = (seq_t)1;
    while (n > 0) {
        if ((n & 1ULL) == 0ULL) {
            num *= (seq_t)2;
            n >>= 1;
        } else {
            idx_t x = n + 1;
            unsigned v;
            unsigned f;
            if (x == 0) {
                v = 64;
                f = 1;
            } else {
                v = 0;
                idx_t y = x;
                while ((y & 1ULL) == 0ULL) {
                    v++;
                    y >>= 1;
                }
                f = ((x & (x - 1)) == 0ULL) ? 1u : 0u;
            }
            num *= (seq_t)(v + 2 - f);
            den *= (seq_t)v;
            n = (n - 1) >> 1;
        }
        seq_t g = A323506_gcd(num, den);
        if (g > 1) {
            num /= g;
            den /= g;
        }
    }
    return num / den;
}
