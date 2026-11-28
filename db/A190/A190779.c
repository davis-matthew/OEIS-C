/*
 * A190779  Positions of 3 in A190775.
 * https://oeis.org/A190779
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 3 in A190775, where A190775(m) =
 *            floor((3*m+2)/sqrt(2)) - 3*floor(m/sqrt(2)) - 1; found by a scan
 *            of m = 1, 2, 3,
 * Range:     u8 n <= 35, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A190779_u128;

static uint64_t A190779_fl(uint64_t k) {
    A190779_u128 kk = (A190779_u128)k * k;
    uint64_t lo = 0, hi = k, ans = 0;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if ((A190779_u128)2 * mid * mid <= kk) {
            ans = mid;
            lo = mid + 1;
        } else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return ans;
}

static int A190779_is3(uint64_t m) {
    uint64_t t1 = A190779_fl(3 * m + 2);
    uint64_t t2 = A190779_fl(m);
    return (t1 - 3 * t2 - 1) == 3;
}

seq_t a(idx_t n) {
    static uint64_t cache_n = 0, cache_m = 0;
    uint64_t cnt, m;
    if (cache_n != 0 && cache_n <= (uint64_t)n) {
        cnt = cache_n;
        m = cache_m;
    } else {
        cnt = 0;
        m = 0;
    }
    while (cnt < (uint64_t)n) {
        m++;
        if (A190779_is3(m)) cnt++;
    }
    cache_n = cnt;
    cache_m = m;
    return (seq_t)m;
}
