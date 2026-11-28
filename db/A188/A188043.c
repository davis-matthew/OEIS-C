/*
 * A188043  Positions of 1 in A188041; complement of A188042.
 * https://oeis.org/A188043
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 3 with A188041(m) = 1, i.e. floor(m*sqrt(2)) -
 *            floor((m-3)*sqrt(2)) - 4 = 1 (search)
 * Range:     u8 n <= 61, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(sqrt(x)) for 64-bit x, exact */
static uint64_t A188043_isqrt_u64(uint64_t x) {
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

/* floor(k*sqrt(2)) for k >= 0 */
static uint64_t A188043_floor_k_sqrt2(uint64_t k) {
    return A188043_isqrt_u64(2 * k * k);
}

seq_t a(idx_t n) {
    idx_t count = 0;
    /* floor(k*sqrt2) for k = m-3, m-2, m-1 at m = 3 */
    uint64_t p3 = A188043_floor_k_sqrt2(0);
    uint64_t p2 = A188043_floor_k_sqrt2(1);
    uint64_t p1 = A188043_floor_k_sqrt2(2);
    for (uint64_t m = 3;; m++) {
        uint64_t cur = A188043_floor_k_sqrt2(m);
        if (cur - p3 == 5) {
            count++;
            if (count == n) return (seq_t)m;
        }
        p3 = p2;
        p2 = p1;
        p1 = cur;
    }
}
