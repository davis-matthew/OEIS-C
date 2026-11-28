/*
 * A158233  a(n) = A120070(n+1)*A120070(n+2) mod 9.
 * https://oeis.org/A158233
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A120070(n+1)*A120070(n+2) mod 9, where A120070 is the
 *            triangle T(m,r) = m^2 - r^2 (m >= 2, 1 <= r <= m-1) read by
 *            rows, with offset 2
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A120070_mod9(uint64_t k)
{
    uint64_t p = k - 2;
    /* largest j with j(j+1)/2 <= p, by binary search */
    uint64_t lo = 0, hi = ((uint64_t)1 << 33);
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t <= (unsigned __int128)p)
            lo = mid;
        else
            hi = mid - 1;
    }
    uint64_t j = lo;
    uint64_t m = j + 2;
    uint64_t pos = (uint64_t)((unsigned __int128)p - (unsigned __int128)j * (j + 1) / 2);
    uint64_t r = pos + 1;
    uint64_t m9 = m % 9, r9 = r % 9;
    return (m9 * m9 + 9 - (r9 * r9) % 9) % 9;
}

seq_t a(idx_t n)
{
    uint64_t x = A120070_mod9((uint64_t)n + 1);
    uint64_t y = A120070_mod9((uint64_t)n + 2);
    return (seq_t)((x * y) % 9);
}
