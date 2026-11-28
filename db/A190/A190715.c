/*
 * A190715  Positions of 4 in A190710.
 * https://oeis.org/A190715
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190710(k) = 4, where A190710(k) =
 *            floor((4k+3)*sqrt(3)) - 4*floor(k*sqrt(3)) - 5; found by linear
 *            search
 * Range:     u8 n <= 13, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190715_floor_sqrt3(uint64_t k)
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

static uint64_t A190715_val(uint64_t k)
{
    return A190715_floor_sqrt3(4ULL * k + 3ULL) - 4ULL * A190715_floor_sqrt3(k) - 5ULL;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    uint64_t target = (uint64_t)n;
    while (count < target) {
        k++;
        if (A190715_val(k) == 4ULL) count++;
    }
    return (seq_t)k;
}
