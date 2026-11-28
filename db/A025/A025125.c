/*
 * A025125  a(n) = s(1)*s(n) + s(2)*s(n-1) + ... + s(k)*s(n-k+1), where k =
 *          floor(n/2), s = A023533.
 * https://oeis.org/A025125
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} t(i)*t(n+2-i), where t(x) = 1 if x
 *            is a tetrahedral number m(m+1)(m+2)/6 (m>=1), else 0 (this
 *            indexing matches the listed terms)
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A025125_is_tet(uint64_t x)
{
    uint64_t m = 1;
    for (;;) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (t == x) return 1;
        if (t > x) return 0;
        m++;
    }
}

seq_t a(idx_t n)
{
    uint64_t k = n / 2;
    seq_t total = 0;
    for (uint64_t m = 1;; m++) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (t > k) break;
        uint64_t i = (uint64_t)t;
        uint64_t j = n + 2 - i;
        if (A025125_is_tet(j)) total++;
    }
    return total;
}
