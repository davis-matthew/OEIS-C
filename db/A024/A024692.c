/*
 * A024692  a(n) = s(1)s(n) + s(2)s(n-1) + ... + s(k)s(n+1-k), where k =
 *          floor((n+1)/2), s = A023533.
 * https://oeis.org/A024692
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor((n+1)/2)} A023533(k)*A023533(n-k+1),
 *            where A023533(m)=1 iff m=j(j+1)(j+2)/6; computed by counting
 *            pairs of tetrahedral numbers i<=j (i>=1) with i+j=n+1
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline unsigned __int128 A024692_tet(uint64_t m)
{
    return (unsigned __int128)m * (m + 1) * (m + 2) / 6;
}

static int A024692_is_tet(uint64_t x)
{
    uint64_t lo = 0, hi = 6000000ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A024692_tet(mid) < (unsigned __int128)x) lo = mid + 1;
        else hi = mid;
    }
    return A024692_tet(lo) == (unsigned __int128)x;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n + 1;
    uint64_t cnt = 0;
    for (uint64_t m = 1; ; m++) {
        unsigned __int128 t = A024692_tet(m);
        if (t * 2 > (unsigned __int128)N) break;
        if (A024692_is_tet(N - (uint64_t)t)) cnt++;
    }
    return (seq_t)cnt;
}
