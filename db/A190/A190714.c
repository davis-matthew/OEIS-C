/*
 * A190714  Positions of 3 in A190710.
 * https://oeis.org/A190714
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th term equal to 3 in A190710, where
 *            A190710(k) = floor((4k+3)*sqrt(3)) - 4*floor(k*sqrt(3)) - 5
 *            (search)
 * Range:     u8 n <= 64, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190714_fs3(uint64_t k)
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

static uint64_t A190714_val(uint64_t k)
{
    return A190714_fs3(4ULL * k + 3ULL) - 4ULL * A190714_fs3(k) - 5ULL;
}

seq_t a(idx_t n)
{
    static uint64_t cnt = 0, pos = 0;  /* cnt-th term found at index pos */
    uint64_t target = (uint64_t)n;
    if (target < cnt || target == 0) { cnt = 0; pos = 0; }
    while (cnt < target) {
        pos++;
        if (A190714_val(pos) == 3ULL) cnt++;
    }
    return (seq_t)pos;
}
