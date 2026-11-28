/*
 * A386987  For n >= 2, a(n) is the least r >= 1 such that T(n - r) + ... +
 *          T(n - 1) = T(n + 1) + ... + T(n + r) where T(i) is A010060(i).
 * https://oeis.org/A386987
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least r >= 1 with T(n-r)+...+T(n-1) = T(n+1)+...+T(n+r),
 *            T = A010060 (Thue-Morse); found by direct search
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A010060_t(idx_t x)
{
    int res = 0;
    while (x) {
        res ^= 1;
        x &= x - 1;
    }
    return res;
}

seq_t a(idx_t n)
{
    int left = 0, right = 0;
    for (idx_t r = 1; r <= n; r++) {
        left += A010060_t(n - r);
        right += A010060_t(n + r);
        if (left == right)
            return (seq_t)r;
    }
    return (seq_t)0;
}
