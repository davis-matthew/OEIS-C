/*
 * A190713  Positions of 2 in A190710.
 * https://oeis.org/A190713
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th term of A190710 equal to 2, where
 *            A190710(k) = floor((4k+3)*sqrt(3)) - 4*floor(k*sqrt(3)) - 5
 *            (found by linear search)
 * Range:     u8 n <= 64, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190713_fl3(uint64_t k)
{
    if (k == 0) return 0;
    uint64_t target = 3ULL * k * k;
    uint64_t low = 0, high = 2ULL * k + 2, res = 0;
    while (low <= high) {
        uint64_t mid = (low + high) >> 1;
        if (mid * mid <= target) { res = mid; low = mid + 1; }
        else { if (mid == 0) break; high = mid - 1; }
    }
    return res;
}

seq_t a(idx_t n)
{
    uint64_t count = 0, k = 0;
    uint64_t want = (uint64_t)n;
    while (count < want) {
        k++;
        uint64_t v = A190713_fl3(4ULL * k + 3ULL) - 4ULL * A190713_fl3(k) - 5ULL;
        if (v == 2) count++;
    }
    return (seq_t)k;
}
