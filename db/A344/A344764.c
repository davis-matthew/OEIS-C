/*
 * A344764  a(n) = gcd(n, A011772(n)).
 * https://oeis.org/A344764
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = gcd(n, A011772(n)); A011772(n) found by search over m <
 *            2n for the smallest m with 2n | m(m+1)
 * Range:     u8 n <= 525, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A344764_A011772(idx_t n)
{
    if (n == 0) return 0;
    idx_t limit = 2 * n;
    for (idx_t m = 1; m < limit; ++m) {
        unsigned __int128 p = (unsigned __int128)m * (unsigned __int128)(m + 1);
        if ((idx_t)(p % (unsigned __int128)limit) == 0) return m;
    }
    return limit - 1;
}

seq_t a(idx_t n)
{
    idx_t x = n, y = A344764_A011772(n);
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return (seq_t)x;
}
