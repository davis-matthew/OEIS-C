/*
 * A071993  a(n) = 3*n - 2* A003159(n).
 * https://oeis.org/A071993
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = 3*n - 2*A003159(n), where A003159(n) is found by binary
 *            search on its counting function
 * Range:     i8 n <= 116, i16 n <= 116, i32 n <= 116, i64 n <= 116,
 *            i128 n <= 116, big any n
 * Validated: partial, pass, 116 terms through n = 116 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A003159_count(uint64_t m) {
    uint64_t c = 0;
    while (m > 0) {
        c += (m + 1) / 2;
        m >>= 2;
    }
    return c;
}

static uint64_t A003159_a(uint64_t n) {
    uint64_t lo = n, hi = 2 * n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A003159_count(mid) >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    uint64_t t = A003159_a((uint64_t)n);
    return (seq_t)3 * (seq_t)n - (seq_t)2 * (seq_t)t;
}
