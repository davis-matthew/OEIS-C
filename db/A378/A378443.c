/*
 * A378443  Inverse Möbius transform of A372573.
 * https://oeis.org/A378443
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A372573(d) = tau(k) * #{(x,y): 0<=x<=i,
 *            0<=y<=j, x==y (mod 3)}, where n = 2^i*3^j*k, gcd(k,6)=1
 * Range:     u8 n <= 20000, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t t = n;
    unsigned i = 0, j = 0;
    while (t != 0 && (t & 1) == 0) { i++; t >>= 1; }
    while (t != 0 && t % 3 == 0) { j++; t /= 3; }

    /* number of divisors of the remaining part */
    idx_t tau = 1;
    for (idx_t p = 5; p * p <= t; p += 2) {
        if (t % p == 0) {
            idx_t e = 0;
            while (t % p == 0) { t /= p; e++; }
            tau *= (e + 1);
        }
    }
    if (t > 1) tau *= 2;

    idx_t cnt = 0;
    for (unsigned x = 0; x <= i; x++)
        for (unsigned y = 0; y <= j; y++)
            if ((x % 3) == (y % 3)) cnt++;

    return (seq_t)tau * (seq_t)cnt;
}
