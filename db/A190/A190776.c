/*
 * A190776  Positions of 0 in A190775.
 * https://oeis.org/A190776
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190775(k) = 0, where A190775(k) =
 *            floor((3k+2)/sqrt(2)) - 3*floor(k/sqrt(2)) - 1; found by linear
 *            search
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190776_fds(seq_t k) {
    seq_t kk = k * k;
    seq_t low = 0, high = k, ans = 0;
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

static seq_t A190776_f(seq_t m) {
    return A190776_fds(3 * m + 2) - 3 * A190776_fds(m) - 1;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    seq_t m = 0;
    while (count < n) {
        m++;
        if (A190776_f(m) == 0) count++;
    }
    return m;
}
