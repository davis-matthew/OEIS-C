/*
 * A190442  Positions of 1 in A190440.
 * https://oeis.org/A190442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190440(m) = 1, where A190440(m) =
 *            floor(4*m*phi) - 4*floor(m*phi); found by a linear search, using
 *            floor(m*phi) = floor((m + isqrt(5*m^2))/2) and floor(4*m*phi) =
 *            2*m + isqrt(20*m^2) (exact integer arithmetic)
 * Range:     u8 n <= 63, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190442_isqrt_u64(uint64_t x)
{
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit != 0) {
        if (x >= r + bit) {
            x -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return r;
}

static int A190442_A190440(uint64_t m)
{
    uint64_t f1 = (m + A190442_isqrt_u64(5 * m * m)) / 2;
    uint64_t f4 = 2 * m + A190442_isqrt_u64(20 * m * m);
    return (int)(f4 - 4 * f1);
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A190442_A190440(m) == 1) count++;
    }
    return (seq_t)m;
}
