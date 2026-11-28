/*
 * A189465  Positions of 1 in A189463.
 * https://oeis.org/A189465
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th m >= 1 with floor(3*m*sqrt(5)) - 3*floor(m*sqrt(5))
 *            = 1 (search; floor(c*sqrt5)=isqrt(5*c^2))
 * Range:     u8 n <= 1, u16 n <= 13, u32 n <= 1627, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A189465_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = 1;
    while (r * r <= x) r <<= 1;   /* r > sqrt(x) */
    for (;;) {
        seq_t y = (r + x / r) / 2;
        if (y >= r) break;
        r = y;
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    idx_t m = 0;
    while (cnt < n) {
        m++;
        seq_t mm = (seq_t)m;
        seq_t s = mm * mm;
        seq_t r1 = A189465_isqrt(5 * s);
        seq_t r2 = A189465_isqrt(45 * s);
        if (r2 - 3 * r1 == 1) cnt++;
    }
    return (seq_t)m;
}
