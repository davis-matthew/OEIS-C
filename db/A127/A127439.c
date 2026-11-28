/*
 * A127439  Triangle read by rows, in which row n consists of first n terms of
 *          A054541.
 * https://oeis.org/A127439
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   a(n) = A054541(k), where n = r(r-1)/2 + k with 1 <= k <= r (row
 *            r of the triangle); A054541(1) = 2, A054541(k) = prime(k) -
 *            prime(k-1) for k > 1
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A127439_isp(uint64_t x) {
    if (x < 2) return 0;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

/* A054541(k) for k >= 1 */
static uint64_t A127439_gap(uint64_t k) {
    if (k == 1) return 2;
    uint64_t cnt = 1, cur = 2, prev = 2;
    while (cnt < k) {
        prev = cur;
        cur++;
        while (!A127439_isp(cur)) cur++;
        cnt++;
    }
    return cur - prev;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    /* smallest r with r(r+1)/2 >= n */
    uint64_t lo = 1, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        uint64_t t = (mid % 2 == 0) ? (mid / 2) * (mid + 1) : mid * ((mid + 1) / 2);
        if (t >= (uint64_t)n) hi = mid; else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t before = (r % 2 == 0) ? (r / 2) * (r - 1) : ((r - 1) / 2) * r;
    uint64_t k = (uint64_t)n - before;
    return (seq_t)A127439_gap(k);
}
