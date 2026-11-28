/*
 * A031051  Position of n-th 5 in A031045.
 * https://oeis.org/A031051
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based) of the n-th 5 in the flattened rows of
 *            A031045 (row r = base-8 digits of r, least significant first);
 *            found by binary search on row using a digit count of 5s
 * Range:     u8 n <= 27, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A031051_count5(uint64_t r)
{
    /* number of digits equal to 5 in the base-8 expansions of 0..r-1 */
    uint64_t cnt = 0;
    uint64_t w = 1;
    while (w <= r) {
        uint64_t high = r / (w * 8);
        uint64_t cur = (r / w) % 8;
        uint64_t low = r % w;
        cnt += high * w;
        if (cur > 5) cnt += w;
        else if (cur == 5) cnt += low;
        w *= 8;
    }
    return cnt;
}

static uint64_t A031051_total(uint64_t r)
{
    /* total number of digits in rows 0..r-1 */
    uint64_t tot = 0;
    if (r == 0) return 0;
    tot = 1; /* row 0 */
    uint64_t lo = 1;
    uint64_t L = 1;
    while (lo < r) {
        uint64_t hi = lo * 8;
        uint64_t end = r < hi ? r : hi;
        tot += (end - lo) * L;
        lo = hi;
        L++;
    }
    return tot;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t lo = 0, hi = 8 * N + 8;
    /* smallest r with count5(r+1) >= N */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A031051_count5(mid + 1) >= N) hi = mid;
        else lo = mid + 1;
    }
    uint64_t r = lo;
    uint64_t k = N - A031051_count5(r);
    uint64_t pos = A031051_total(r);
    uint64_t t = r;
    do {
        if (t % 8 == 5) {
            if (--k == 0) break;
        }
        t /= 8;
        pos++;
    } while (t > 0);
    return (seq_t)pos;
}
