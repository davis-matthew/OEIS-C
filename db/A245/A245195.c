/*
 * A245195  a(n) = 2^A014081(n).
 * https://oeis.org/A245195
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = 2^A014081(n), where A014081(n) = popcount(n & (n >> 1))
 *            counts occurrences of "11" in binary n
 * Range:     u8 n <= 510, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t pairs = n & (n >> 1);
    seq_t result = 1;
    while (pairs) {
        pairs &= pairs - 1;
        result *= 2;
    }
    return result;
}
