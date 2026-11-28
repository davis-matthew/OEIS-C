/*
 * A131859  Numbers m such that A131851(m) = 1.
 * https://oeis.org/A131859
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A131851(m) = 1, where A131851(m) =
 *            Sum_{j>=0} (-1)^j * d(2j) and d(k) is bit k of m; found by a
 *            linear search
 * Range:     u8 n <= 64, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A131851_re(uint64_t m)
{
    int r = 0;
    int sign = 1;
    while (m) {
        if (m & 1u)
            r += sign;
        sign = -sign;
        m >>= 2;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    idx_t cnt = 0;
    while (cnt < n) {
        ++m;
        if (A131851_re(m) == 1)
            ++cnt;
    }
    return (seq_t)m;
}
