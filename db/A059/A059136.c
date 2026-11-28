/*
 * A059136  A hierarchical sequence (W3{2,2}c - see A059126).
 * https://oeis.org/A059136
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A059128(3n)+A059128(3n+1)+A059128(3n+2) = 6*A059126(n) -
 *            2, where A059126(3k+1) = 2*(v2(k+1)+1), and A059126(3k) =
 *            A059126(3k+2) = A059126(3k+1) - 1
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A059126_a(idx_t n)
{
    idx_t t = n / 3 + 1;
    idx_t v = 0;
    while ((t & 1) == 0) {
        v++;
        t >>= 1;
    }
    seq_t base = (seq_t)2 * (seq_t)(v + 1);
    return (n % 3 == 1) ? base : (base - 1);
}

seq_t a(idx_t n)
{
    return (seq_t)6 * A059126_a(n) - (seq_t)2;
}
