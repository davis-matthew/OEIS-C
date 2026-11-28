/*
 * A024879  a(n) = s(1)s(n) + s(2)s(n-1) + ... + s(k)s(n-k+1), where k = [ n/2
 *          ], s = A023531.
 * https://oeis.org/A024879
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} s(i)*s(n-i+1), s = A023531 (s(m)=1
 *            iff m=j(j+3)/2, j>=0)
 * Range:     u8 n <= 112, u16 n <= 112, u32 n <= 112, u64 n <= 112,
 *            u128 n <= 112, big any n
 * Validated: partial, pass, 111 terms through n = 112 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A023531_in(uint64_t m)
{
    uint64_t d = 8 * m + 9;
    uint64_t lo = 0, hi = 4294967295ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= d) lo = mid; else hi = mid - 1;
    }
    return lo * lo == d && lo >= 3 && ((lo - 3) % 2 == 0);
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n / 2;
    uint64_t cnt = 0;
    uint64_t j;
    for (j = 1;; j++) {
        uint64_t x = j * (j + 3) / 2;
        if (x > k) break;
        if (A023531_in((uint64_t)n + 1 - x)) cnt++;
    }
    return (seq_t)cnt;
}
