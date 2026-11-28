/*
 * A188320  Positions of 1 in A188318; complement of A188319.
 * https://oeis.org/A188320
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188318, where A188318(k) =
 *            floor(k/sqrt(2)) - 2 - floor((k-4)/sqrt(2)); found by a linear
 *            scan
 * Range:     u8 n <= 211, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188320_isqrt(uint64_t x)
{
    if (x < 2) return x;
    uint64_t r = 1;
    while (r * r <= x && r < 4294967296ULL) r <<= 1;
    uint64_t lo = r >> 1, hi = r;
    if (hi > 4294967295ULL) hi = 4294967295ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

/* floor(k/sqrt(2)) for k >= 0 */
static int64_t A188320_F(uint64_t k)
{
    return (int64_t)A188320_isqrt(k * k / 2);
}

static int A188320_bit(uint64_t k)
{
    int64_t v;
    if (k >= 4)
        v = A188320_F(k) - 2 - A188320_F(k - 4);
    else
        v = A188320_F(k) - 2 + A188320_F(4 - k) + 1;
    return v == 1;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, k = 0;
    while (cnt < (uint64_t)n) {
        k++;
        if (A188320_bit(k)) cnt++;
    }
    return (seq_t)k;
}
