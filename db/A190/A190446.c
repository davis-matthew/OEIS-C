/*
 * A190446  Positions of 0 in A190445.
 * https://oeis.org/A190446
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((4m+1)*phi) - 4*floor(m*phi) - 1 =
 *            0 (A190445(m) = 0); found by linear search, using integer
 *            arithmetic only
 * Range:     u8 none, u16 n <= 3, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190446_isqrt(seq_t x)
{
    if (x == 0) return 0;
    seq_t r = x;
    seq_t y = (r + 1) / 2;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

/* floor(k*phi) = floor((k + floor(k*sqrt5))/2) */
static seq_t A190446_floor_phi(seq_t k)
{
    seq_t s = A190446_isqrt(k * k * (seq_t)5);
    return (k + s) / 2;
}

seq_t a(idx_t n)
{
    seq_t count = 0;
    seq_t target = (seq_t)n;
    seq_t m = 0;
    while (count < target) {
        m++;
        seq_t v = A190446_floor_phi(m * (seq_t)4 + 1) - (seq_t)4 * A190446_floor_phi(m) - (seq_t)1;
        if (v == 0) count++;
    }
    return m;
}
