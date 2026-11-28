/*
 * A329654  a(n) = numerator(b(n)), where b(0) = b(1) = 1 and b(n) =
 *          n*b(n-1)/b(n-2) for n >= 1.
 * https://oeis.org/A329654
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of b(n), b(0) = b(1) = 1, b(n) = n b(n-1)/b(n-2) (exact rationals)
 * Range:     u8 n <= 10, u16 n <= 22, u32 n <= 40, u64 n <= 82, u128 n <= 151,
 *            big any n
 * Validated: full, pass, 3803 terms through n = 3802 (2026-11-26)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    static br x, y;                            /* b(at-1), b(at) */
    static uint64_t at = 0;
    static int started = 0;
    if (!started || (uint64_t)n < at) { br_set_i64(&x, 1, 1); br_set_i64(&y, 1, 1); at = 1; started = 1; }
    if (n == 0) return 1;
    while (at < (uint64_t)n) {
        at++;
        br z = {{0}, {0}, 0}, inv = {{0}, {0}, 0};
        bn_copy(&inv.num, &x.den); bn_copy(&inv.den, &x.num); inv.neg = 0;
        br_mul(&z, &y, &inv);
        br_mul_i64(&z, (int64_t)at, 1);
        br_copy(&x, &y); br_copy(&y, &z);
        br_free(&z); br_free(&inv);
    }
    return br_num_seq(&y);
}
