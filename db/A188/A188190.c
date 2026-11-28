/*
 * A188190  Positions of 0 in A188189; complement of A188191.
 * https://oeis.org/A188190
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188189(m) = 0, where A188189(m) =
 *            floor(m*sqrt(5)) - floor(2*sqrt(5)) - floor((m-2)*sqrt(5));
 *            computed by a linear scan
 * Range:     u8 n <= 4, u16 n <= 61, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188190_isqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t res = 0;
    seq_t bit = 1;
    while (bit <= x / 4) bit <<= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

/* A188189(m) for m >= 1 */
static int A188190_val(seq_t m)
{
    if (m == 1) return 1;
    seq_t f1 = A188190_isqrt((seq_t)5 * m * m);
    seq_t k = m - 2;
    seq_t f3 = A188190_isqrt((seq_t)5 * k * k);
    seq_t d = f1 - f3 - 4;
    return d != 0 ? 1 : 0;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n) {
        m++;
        if (A188190_val(m) == 0) count++;
    }
    return m;
}
