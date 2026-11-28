/*
 * A195828  Triangle read by rows with T(n,k) = n - A001082(k), n>=1, k>=1, if
 *          (n - A001082(k))>=0.
 * https://oeis.org/A195828
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = r - A001082(k+1) where the triangle has row r (r>=1)
 *            listing r - g(k) for k=1,2,... while g(k) <= r, with g(k) = m^2
 *            - m - floor(m/2)^2, m = k+1 (1, 5, 8, 16, ...); a(n) is the n-th
 *            entry of the rows concatenated (found by scanning rows)
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A195828_g(uint64_t k)
{
    uint64_t m = k + 1;
    uint64_t h = m >> 1;
    return m * m - m - h * h;
}

seq_t a(idx_t n)
{
    uint64_t r = 1;
    uint64_t len = 0;
    uint64_t cum = 0;
    uint64_t nn = (uint64_t)n;
    while (1) {
        while (A195828_g(len + 1) <= r)
            ++len;
        if (cum + len >= nn)
            break;
        cum += len;
        ++r;
    }
    uint64_t k = nn - cum; /* 1-based column */
    return (seq_t)(r - A195828_g(k));
}
