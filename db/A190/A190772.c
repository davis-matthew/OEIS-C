/*
 * A190772  Positions of 1 in A190770.
 * https://oeis.org/A190772
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th m >= 1 (k = n) with A190770(m) = 1, where A190770(m)
 *            = floor((3m+1)/sqrt(2)) - 3*floor(m/sqrt(2)); found by linear
 *            search
 * Range:     u8 n <= 3, u16 n <= 40, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190772_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = x;
    for (;;) {
        seq_t y = (r + x / r) / 2;
        if (y >= r) break;
        r = y;
    }
    return r;
}

/* floor(x / sqrt(2)) = floor(sqrt(x*x/2)) */
static seq_t A190772_fdiv(seq_t x)
{
    return A190772_isqrt((x * x) / 2);
}

static seq_t A190772_val(seq_t m)
{
    return A190772_fdiv(3 * m + 1) - 3 * A190772_fdiv(m);
}

seq_t a(idx_t n)
{
    seq_t m = 0;
    idx_t count = 0;
    while (count < n) {
        m++;
        if (A190772_val(m) == 1) count++;
    }
    return m;
}
