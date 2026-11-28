/*
 * A187951  Positions of 0 in A187950; complement of A187952.
 * https://oeis.org/A187951
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((m+4)*phi) - floor(m*phi) - 6 = 0
 *            (A187950(m) = 0), phi=(1+sqrt(5))/2; found by a linear scan
 * Range:     u8 n <= 1, u16 n <= 58, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(sqrt(x)) by Newton iteration */
static seq_t A187951_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = x;
    seq_t y = (r + x / r) / 2;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

/* floor(m*phi) = floor((m + floor(sqrt(5 m^2))) / 2) */
static seq_t A187951_fphi(seq_t m)
{
    return (m + A187951_isqrt((seq_t)5 * m * m)) / 2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 1;
    seq_t f0 = A187951_fphi((seq_t)1);
    seq_t f1 = A187951_fphi((seq_t)2);
    seq_t f2 = A187951_fphi((seq_t)3);
    seq_t f3 = A187951_fphi((seq_t)4);
    seq_t f4 = A187951_fphi((seq_t)5);
    for (;;) {
        /* A187950(m) = f(m+4) - f(m) - 6 */
        if (f4 - f0 == (seq_t)6) {
            count++;
            if (count == n) return (seq_t)m;
        }
        m++;
        f0 = f1; f1 = f2; f2 = f3; f3 = f4;
        f4 = A187951_fphi((seq_t)m + 4);
    }
}
