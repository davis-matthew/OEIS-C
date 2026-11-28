/*
 * A031049  Position of n-th 3 in A031045.
 * https://oeis.org/A031049
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (0-based) of the n-th 3 in A031045, the base-8
 *            digits of 0,1,2,... each written least significant first; found
 *            by a linear scan over rows
 * Range:     u8 n <= 30, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t pos = 0;
    idx_t r = 0;
    while (1) {
        idx_t t = r;
        idx_t k = 0;
        do {
            if ((t & 7) == 3) {
                count++;
                if (count == n)
                    return (seq_t)(pos + k);
            }
            t >>= 3;
            k++;
        } while (t > 0);
        pos += k;
        r++;
    }
}
