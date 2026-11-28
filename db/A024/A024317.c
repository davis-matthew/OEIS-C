/*
 * A024317  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023531, t = A023532.
 * https://oeis.org/A024317
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor((n+1)/2)} A023531(k)*A023532(n-k+1),
 *            where A023531(k)=1 iff k=m(m+3)/2, A023532(j)=0 iff j=m(m+3)/2
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A024317_is_form(uint64_t j)
{
    uint64_t lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 v = ((unsigned __int128)mid * (mid + 3)) / 2;
        if (v < j) lo = mid + 1; else hi = mid;
    }
    unsigned __int128 v = ((unsigned __int128)lo * (lo + 3)) / 2;
    return v == j;
}

seq_t a(idx_t n)
{
    seq_t cnt = 0;
    uint64_t lim = ((uint64_t)n + 1) / 2;
    for (uint64_t m = 1;; m++) {
        unsigned __int128 k128 = ((unsigned __int128)m * (m + 3)) / 2;
        if (k128 > lim) break;
        uint64_t k = (uint64_t)k128;
        uint64_t j = (uint64_t)n - k + 1;
        if (!A024317_is_form(j)) cnt++;
    }
    return cnt;
}
