/*
 * A190192  Positions of 0 in A190191; complement of A190193.
 * https://oeis.org/A190192
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190191(m) = 0, where A190191(m) =
 *            floor(m*(sqrt(2)+1/sqrt(2))) - floor(m*sqrt(2)) -
 *            floor(m/sqrt(2)); found by a linear scan using exact integer
 *            square roots
 * Range:     u8 n <= 127, u16 n <= 5500, u32 n <= 5500, u64 n <= 5500,
 *            u128 n <= 5500, big any n
 * Validated: full, pass, 5500 terms through n = 5500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190192_isqrt(uint64_t x) {
    uint64_t r = (uint64_t)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static int A190192_is_zero(uint64_t m) {
    uint64_t m2 = m * m;
    uint64_t f1 = A190192_isqrt(2 * m2);        /* floor(m*sqrt2) */
    uint64_t f2 = A190192_isqrt(m2 / 2);        /* floor(m/sqrt2) */
    uint64_t f3 = A190192_isqrt(9 * m2 / 2);    /* floor(3m/sqrt2) */
    return f3 == f1 + f2;
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A190192_is_zero(m)) count++;
    }
    return (seq_t)m;
}
