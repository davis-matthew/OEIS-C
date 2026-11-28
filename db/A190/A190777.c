/*
 * A190777  Positions of 1 in A190775.
 * https://oeis.org/A190777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190775(m) = 1, where A190775(m) =
 *            floor((3m+2)/sqrt(2)) - 3*floor(m/sqrt(2)) - 1; found by a
 *            linear search
 * Range:     u8 n <= 1, u16 n <= 26, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190777_floor_div_sqrt2(seq_t k) {
    seq_t kk = k * k;
    seq_t low = 0;
    seq_t high = k;
    seq_t ans = 0;
    while (low <= high) {
        seq_t mid = (low + high) >> 1;
        seq_t val = 2 * mid * mid;
        if (val <= kk) {
            ans = mid;
            low = mid + 1;
        } else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return ans;
}

static seq_t A190777_A190775_a(seq_t ns) {
    seq_t term1 = A190777_floor_div_sqrt2(3 * ns + 2);
    seq_t term2 = A190777_floor_div_sqrt2(ns);
    return term1 - 3 * term2 - 1;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    seq_t m = 0;
    while (count < n) {
        m++;
        if (A190777_A190775_a(m) == 1) count++;
    }
    return m;
}
