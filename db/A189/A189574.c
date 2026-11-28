/*
 * A189574  Partial sums of A189572.
 * https://oeis.org/A189574
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor((sqrt(2)-1)*n + 1 - sqrt(2)/2) =
 *            floor(isqrt(2*(2n-1)^2)/2) - n + 1 (partial sums of A189572
 *            telescope)
 * Range:     u8 n <= 6, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A189574_isqrt(seq_t v)
{
    seq_t res = 0;
    seq_t bit = 1;
    while (bit <= v / 4) bit <<= 2;
    while (bit != 0) {
        if (v >= res + bit) {
            v -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n * 2 - 1;
    seq_t v = m * m * 2;
    seq_t r = A189574_isqrt(v) / 2;
    return r - (seq_t)n + 1;
}
