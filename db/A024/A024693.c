/*
 * A024693  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023533, t = A014306.
 * https://oeis.org/A024693
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor((n+1)/2)} A023533(k)*A014306(n+1-k),
 *            where A023533(k)=1 iff k is a tetrahedral number m(m+1)(m+2)/6,
 *            and A014306 = 1 - A023533
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A024693_is_tet(uint64_t x)
{
    uint64_t m;
    for (m = 0;; m++) {
        unsigned __int128 v = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (v == x) return 1;
        if (v > x) return 0;
    }
}

seq_t a(idx_t n)
{
    uint64_t K = (n + 1) / 2;
    seq_t total = 0;
    uint64_t m;
    for (m = 1;; m++) {
        unsigned __int128 v = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (v > K) break;
        if (!A024693_is_tet(n + 1 - (uint64_t)v)) total++;
    }
    return total;
}
