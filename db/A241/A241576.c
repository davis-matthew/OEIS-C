/*
 * A241576  Third differences of A001521.
 * https://oeis.org/A241576
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A(n+3) - 3*A(n+2) + 3*A(n+1) - A(n), where A = A001521:
 *            A(1) = 1, A(n) = floor(sqrt(2)^(n-1)) + floor(sqrt(2)^(n-2)) for
 *            n > 1
 * Range:     u8 n <= 20, u16 n <= 30, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/pow2.h"

static seq_t A001521_sqrt2_scaled(idx_t m) {
    seq_t r = 1;
    seq_t rem = 1;
    for (idx_t j = 1; j <= m; j++) {
        int bit = rem > r;
        if (j < m) {
            if (bit) rem = (rem - r) * 4 - 1;
            else rem = rem * 4;
        }
        r = r * 2 + (bit ? 1 : 0);
    }
    return r;
}

static seq_t A001521_fsqrt(idx_t k) {
    if (k % 2 == 0) return pow2(k / 2);
    return A001521_sqrt2_scaled((k - 1) / 2);
}

static seq_t A001521_a(idx_t n) {
    if (n <= 1) return 1;
    return A001521_fsqrt(n - 1) + A001521_fsqrt(n - 2);
}

seq_t a(idx_t n) {
    seq_t x = A001521_a(n + 3) - A001521_a(n);
    seq_t y = A001521_a(n + 2) - A001521_a(n + 1);
    return x - 3 * y;
}
