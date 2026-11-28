/*
 * A338247  Inverse permutation to A338245.
 * https://oeis.org/A338247
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 0; for n > 0, write n in balanced ternary (leading digit
 *            1), replace each digit -1 by 2 to get m = A132141(k); then a(n)
 *            = k = m - (3^L - 1)/2, where 3^L <= m < 2*3^L
 * Range:     u8 n <= 121, u16 n <= 9841, u32 n <= 9841, u64 n <= 9841,
 *            u128 n <= 9841, big any n
 * Validated: full, pass, 9842 terms through n = 9841 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t v = (seq_t)n;
    seq_t m = 0;
    seq_t w = 1;      /* current power of 3 */
    seq_t p = 1;      /* power of 3 of the last (leading) digit */
    while (v > 0) {
        int r = (int)(v % 3);
        if (r == 0) {
            v = v / 3;
        } else if (r == 1) {
            m += w;
            v = (v - 1) / 3;
        } else {
            m += w * (seq_t)2;
            v = (v + 1) / 3;
        }
        p = w;
        if (v > 0) w *= 3;
    }
    return m - (p - 1) / 2;
}
