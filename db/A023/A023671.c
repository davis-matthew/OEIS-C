/*
 * A023671  Convolution of A023533 and A014306.
 * https://oeis.org/A023671
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A023533(n-j+1)*(1 - A023533(j)); counts
 *            tetrahedral k <= n (k = m(m+1)(m+2)/6, m>=1) with n-k+1 not
 *            tetrahedral
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A023671_tet(uint64_t m)
{
    return (unsigned __int128)m * (m + 1) * (m + 2) / 6;
}

static int A023671_is_tet(uint64_t k)
{
    uint64_t m;
    for (m = 1;; ++m) {
        unsigned __int128 t = A023671_tet(m);
        if (t == (unsigned __int128)k) return 1;
        if (t > (unsigned __int128)k) return 0;
    }
}

seq_t a(idx_t n)
{
    seq_t result = 0;
    uint64_t m;
    for (m = 1;; ++m) {
        unsigned __int128 t = A023671_tet(m);
        if (t > (unsigned __int128)n) break;
        uint64_t j = (uint64_t)n - (uint64_t)t + 1;
        if (!A023671_is_tet(j)) result += 1;
    }
    return result;
}
