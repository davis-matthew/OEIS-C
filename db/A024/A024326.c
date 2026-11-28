/*
 * A024326  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023531, t = A023533.
 * https://oeis.org/A024326
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor((n+1)/2)} A023531(j)*A023533(n-j+1),
 *            where A023531(j)=1 iff j=m(m+3)/2 and A023533(i)=1 iff
 *            i=m(m+1)(m+2)/6
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A024326_is_tetra(uint64_t x)
{
    uint64_t lo = 0, hi = 5000000ULL;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 v = (unsigned __int128)mid * (mid + 1) * (mid + 2) / 6;
        if (v == x) return 1;
        if (v < x) lo = mid + 1;
        else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t k = (n + 1) / 2;
    uint64_t cnt = 0;
    uint64_t m;
    for (m = 1; ; m++) {
        uint64_t j = m * (m + 3) / 2;
        if (j > k) break;
        if (A024326_is_tetra(n - j + 1)) cnt++;
    }
    return (seq_t)cnt;
}
