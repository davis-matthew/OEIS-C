/*
 * A300577  a(n) is the decimal expansion of A300558(n).
 * https://oeis.org/A300577
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = value of the binary string obtained by concatenating, for
 *            k = n down to 1, the binary representation of k written k times
 *            (A300558(n) read in base 2)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 6, u128 n <= 8,
 *            big any n
 * Validated: full, pass, 35 terms through n = 35 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t result = 0;
    for (idx_t k = n; k >= 1; --k) {
        unsigned L = 0;
        idx_t t = k;
        while (t) { ++L; t >>= 1; }
        for (idx_t j = 0; j < k; ++j) {
            result = (result << L) | (seq_t)k;
        }
    }
    return result;
}
