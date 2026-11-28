/*
 * A190767  Positions of 0 in A190766.
 * https://oeis.org/A190767
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(3m/sqrt(2)) - 3*floor(m/sqrt(2)) =
 *            0 (A190766(m)=0); found by linear search using exact integer
 *            square roots
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static int A190767_is_zero(uint64_t m) {
    unsigned __int128 mm = (unsigned __int128)m * m;
    uint64_t f1 = (uint64_t)isqrt_u128(mm / 2);          /* floor(m/sqrt2) */
    uint64_t f3 = (uint64_t)isqrt_u128(mm * 9 / 2);      /* floor(3m/sqrt2) */
    return f3 == 3 * f1;
}

seq_t a(idx_t n) {
    uint64_t cnt = 0, m = 0;
    while (cnt < (uint64_t)n) {
        m++;
        if (A190767_is_zero(m)) cnt++;
    }
    return (seq_t)m;
}
