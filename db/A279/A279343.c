/*
 * A279343  a(1) = 0, and for n > 1, if A079559(n) = 0, a(n) = 1 +
 *          2*a(A256992(n)), otherwise a(n) = 2*a(A256992(n)).
 * https://oeis.org/A279343
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = 2*a(A256992(n)) + [n not of the form
 *            2k - popcount(k)], where A256992(n) = k if n = 2k - popcount(k),
 *            otherwise n - #{k >= 1 : 2k - popcount(k) < n}. Computed
 *            iteratively with a binary search for k
 * Range:     u8 n <= 130, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A279343_f(uint64_t k) {
    uint64_t p = 0, t = k;
    while (t) { p += t & 1; t >>= 1; }
    return 2 * k - p;
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    unsigned char bits[128];
    int cnt = 0;
    while (m > 1) {
        /* smallest k >= 1 with f(k) >= m */
        uint64_t lo = 1, hi = m;
        while (lo < hi) {
            uint64_t mid = lo + (hi - lo) / 2;
            if (A279343_f(mid) >= m) hi = mid; else lo = mid + 1;
        }
        if (A279343_f(lo) == m) {
            bits[cnt++] = 0;
            m = lo;
        } else {
            bits[cnt++] = 1;
            m = m - (lo - 1);
        }
    }
    seq_t res = 0;
    while (cnt > 0) {
        --cnt;
        res = res * 2 + (seq_t)bits[cnt];
    }
    return res;
}
