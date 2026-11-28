/*
 * A346614  Inverse Moebius transform of A011772.
 * https://oeis.org/A346614
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} A011772(d), where A011772(d) = smallest m >= 1
 *            with d | m(m+1)/2 (found by search, m < 2d)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A011772_a(uint64_t n)
{
    if (n == 0) return 0;
    uint64_t limit = n * 2u;
    for (uint64_t m = 1; m < limit; ++m) {
        unsigned __int128 t = (m % 2 == 0)
            ? (unsigned __int128)(m / 2) * (m + 1)
            : (unsigned __int128)m * ((m + 1) / 2);
        if (t % n == 0) return m;
    }
    return limit - 1;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (uint64_t d = 1; d * d <= (uint64_t)n; ++d) {
        if ((uint64_t)n % d == 0) {
            s += (seq_t)A011772_a(d);
            uint64_t e = (uint64_t)n / d;
            if (e != d) s += (seq_t)A011772_a(e);
        }
    }
    return s;
}
