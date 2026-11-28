/*
 * A188469  Positions of 1 in A188467; complement of A188468.
 * https://oeis.org/A188469
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188467, where A188467(m) = 6 -
 *            floor(m*phi) - floor((4-m)*phi), phi=(1+sqrt(5))/2. Found by
 *            scanning m
 * Range:     u8 n <= 3, u16 n <= 60, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188469_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = 1;
    seq_t t = x;
    while (t > 0) { t >>= 2; r <<= 1; }   /* r >= sqrt(x) */
    for (;;) {
        seq_t y = (r + x / r) / 2;
        if (y >= r) break;
        r = y;
    }
    return r;
}

static seq_t A188469_fphi(seq_t k)
{
    return (k + A188469_isqrt(5 * k * k)) / 2;
}

seq_t a(idx_t n)
{
    if (n == 1) return 1;
    if (n == 2) return 3;
    seq_t count = 2;
    seq_t m = 4;
    for (;;) {
        m++;
        /* for m>4: A188467(m) = 7 - floor(m*phi) + floor((m-4)*phi) ; equals 1 iff diff == 6 */
        seq_t d = A188469_fphi(m) - A188469_fphi(m - 4);
        if (d == 6) {
            count++;
            if (count == (seq_t)n) return m;
        }
    }
}
