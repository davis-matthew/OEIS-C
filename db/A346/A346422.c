/*
 * A346422  a(n) = (1 + A014081(n))*a(A053645(n)) for n > 0 with a(0) = 1.
 * https://oeis.org/A346422
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = (1 + A014081(n))*a(A053645(n)) for n > 0, a(0) = 1
 *            (computed iteratively by stripping the top bit)
 * Range:     u8 n <= 62, u16 n <= 510, u32 n <= 8190, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A014081_cnt(idx_t n) {
    idx_t pairs = n & (n >> 1);
    unsigned count = 0;
    while (pairs) {
        pairs &= pairs - 1;
        ++count;
    }
    return count;
}

seq_t a(idx_t n) {
    seq_t result = 1;
    while (n > 0) {
        result *= (seq_t)(1 + A014081_cnt(n));
        /* A053645: clear the top bit */
        idx_t top = 1;
        idx_t t = n;
        while (t >>= 1) top <<= 1;
        n -= top;
    }
    return result;
}
