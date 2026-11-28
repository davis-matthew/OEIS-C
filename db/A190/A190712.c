/*
 * A190712  Positions of 1 in A190710.
 * https://oeis.org/A190712
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A190710, where A190710(k) =
 *            floor((4k+3)*sqrt(3)) - 4*floor(k*sqrt(3)) - 5; found by a
 *            linear scan over k
 * Range:     u8 n <= 63, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190712_floor_sqrt3(uint64_t k)
{
    if (k == 0) return 0;
    uint64_t target = 3ULL * k * k;
    uint64_t low = 0, high = 2ULL * k + 2, res = 0;
    while (low <= high) {
        uint64_t mid = (low + high) >> 1;
        if (mid * mid <= target) {
            res = mid;
            low = mid + 1;
        } else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return res;
}

static uint64_t A190712_A190710(uint64_t k)
{
    return A190712_floor_sqrt3(4ULL * k + 3ULL) - 4ULL * A190712_floor_sqrt3(k) - 5ULL;
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < target) {
        k++;
        if (A190712_A190710(k) == 1ULL) count++;
    }
    return (seq_t)k;
}
