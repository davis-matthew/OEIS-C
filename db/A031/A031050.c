/*
 * A031050  Position of n-th 4 in A031045.
 * https://oeis.org/A031050
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (offset 0) in A031045 of the n-th digit 4; found
 *            by binary search on the count of base-8 digits 4 in 0..x, then
 *            the digit offset of that 4 inside the reversed base-8 row of x
 * Range:     u8 n <= 30, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of base-8 digits equal to 4 over 0..m (inclusive) */
static uint64_t A031050_count4(uint64_t m)
{
    uint64_t cnt = 0, p = 1;
    while (p <= m) {
        uint64_t higher = m / p / 8;
        uint64_t cur = (m / p) % 8;
        uint64_t lower = m % p;
        cnt += higher * p;
        if (cur > 4) cnt += p;
        else if (cur == 4) cnt += lower + 1;
        if (p > UINT64_MAX / 8) break;
        p *= 8;
    }
    return cnt;
}

/* total number of base-8 digits of 0..m-1 (0 counts as one digit) */
static uint64_t A031050_digits(uint64_t m)
{
    if (m == 0) return 0;
    uint64_t total = 1; /* the number 0 */
    uint64_t lo = 1;    /* 8^(L-1) */
    uint64_t L = 1;
    while (lo < m) {
        uint64_t hi = (lo > UINT64_MAX / 8) ? UINT64_MAX : lo * 8;
        uint64_t top = (m < hi) ? m : hi;
        total += (top - lo) * L;
        if (hi == UINT64_MAX) break;
        lo = hi;
        L++;
    }
    return total;
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    uint64_t lo = 1, hi = 16 * target + 16;
    /* smallest x with count4(0..x) >= target */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A031050_count4(mid) >= target) hi = mid;
        else lo = mid + 1;
    }
    uint64_t x = lo;
    uint64_t r = target - A031050_count4(x - 1); /* which 4 within x, >= 1 */
    uint64_t k = 0, t = x;
    while (t > 0) {
        if (t % 8 == 4) {
            r--;
            if (r == 0) break;
        }
        t /= 8;
        k++;
    }
    return (seq_t)(A031050_digits(x) + k);
}
