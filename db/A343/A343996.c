/*
 * A343996  a(n) = A011772(n) if that number is odd, otherwise A011772(n)+1.
 * https://oeis.org/A343996
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A011772(n) if odd, else A011772(n)+1; A011772 found by
 *            search for least m with n | m(m+1)/2
 * Range:     u8 n <= 255, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A011772_a(idx_t n)
{
    if (n == 0) return 0;
    idx_t limit = n * 2u;
    for (idx_t m = 1; m < limit; ++m) {
        unsigned __int128 x = (m & 1u) ? (unsigned __int128)m * (unsigned __int128)((m + 1) / 2)
                                       : (unsigned __int128)(m / 2) * (unsigned __int128)(m + 1);
        if (x % n == 0)
            return (seq_t)m;
    }
    return (seq_t)(limit - 1);
}

seq_t a(idx_t n)
{
    seq_t r = A011772_a(n);
    if ((r & 1) == 0) r = r + 1;
    return r;
}
