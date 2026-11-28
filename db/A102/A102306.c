/*
 * A102306  Numbers k such that A083500(k) differs from A102305(k).
 * https://oeis.org/A102306
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A083500(k) != A102305(k) = k^2+2k+3;
 *            computed by search (A083500(k) <= k^2+2k+3 via m=k+1, so differ
 *            iff a smaller cube m^3 = 1 mod k exists with k^2 < m^3 <= k^3)
 * Range:     u8 n <= 2, u16 n <= 18, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A102306_differs(seq_t k)
{
    seq_t sq = k * k;
    seq_t m = 1;
    while (m * m * m <= sq) ++m;
    for (; m <= k; ++m) {
        seq_t t = m * m * m - 1;
        if (t % k == 0) return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    while (count < n) {
        ++k;
        if (A102306_differs(k)) ++count;
    }
    return k;
}
