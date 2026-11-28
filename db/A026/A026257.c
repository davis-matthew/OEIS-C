/*
 * A026257  a(n) = (1/2)*(s(n) + 1), where s(n) is the n-th odd number in
 *          A026255.
 * https://oeis.org/A026257
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (s(n)+1)/2, where s(n) is the n-th odd term of A026255;
 *            computed by scanning A026255(m), m = 1, 2, ..., and counting odd
 *            terms. A026255 swaps floor(k*sqrt(3)) and
 *            floor(k*(3+sqrt(3))/2), whose ranges are complementary Beatty
 *            sequences
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* floor(sqrt(x)) for 64-bit x, using integer binary search */
static uint64_t A026257_isqrt64(uint64_t x)
{
    uint64_t lo = 0, hi = 4294967296ULL; /* answer < 2^32 */
    while (hi - lo > 1) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x) lo = mid;
        else hi = mid;
    }
    return lo;
}

/* floor(k*sqrt(3)) */
static uint64_t A026255_A(uint64_t k)
{
    return A026257_isqrt64(3 * k * k);
}

/* floor(k*(3+sqrt(3))/2) */
static uint64_t A026255_B(uint64_t k)
{
    return (3 * k + A026255_A(k)) / 2;
}

static uint64_t A026255_a(uint64_t n)
{
    uint64_t low, high, mid, val;

    low = 1; high = n;
    while (low <= high) {
        mid = low + (high - low) / 2;
        val = A026255_A(mid);
        if (val == n) return A026255_B(mid);
        if (val < n) low = mid + 1;
        else high = mid - 1;
    }
    low = 1; high = n;
    while (low <= high) {
        mid = low + (high - low) / 2;
        val = A026255_B(mid);
        if (val == n) return A026255_A(mid);
        if (val < n) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    uint64_t m = 0;
    uint64_t s = 0;
    if (n == 0) return 0;
    while (cnt < n) {
        m++;
        s = A026255_a(m);
        if ((s & 1) == 1) cnt++;
    }
    return (seq_t)((s + 1) / 2);
}
