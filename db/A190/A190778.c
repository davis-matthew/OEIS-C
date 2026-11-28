/*
 * A190778  Positions of 2 in A190775.
 * https://oeis.org/A190778
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in A190775, where A190775(m) =
 *            floor((3m+2)/sqrt(2)) - 3*floor(m/sqrt(2)) - 1; found by
 *            scanning m upward
 * Range:     u8 n <= 2, u16 n <= 29, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190778_fds2(seq_t k) {
    seq_t kk = k * k;
    seq_t low = 0, high = k, ans = 0;
    while (low <= high) {
        seq_t mid = (low + high) >> 1;
        if (2 * mid * mid <= kk) {
            ans = mid;
            low = mid + 1;
        } else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return ans;
}

static seq_t A190778_A190775(seq_t m) {
    seq_t t1 = A190778_fds2(3 * m + 2);
    seq_t t2 = A190778_fds2(m);
    return t1 - 3 * t2 - 1;
}

seq_t a(idx_t n) {
    seq_t count = 0;
    seq_t m = 0;
    seq_t target = (seq_t)n;
    while (count < target) {
        m++;
        if (A190778_A190775(m) == 2) count++;
    }
    return m;
}
