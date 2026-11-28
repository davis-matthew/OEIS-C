/*
 * A031102  Position of n-th 1 in A031100.
 * https://oeis.org/A031102
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the concatenation of
 *            base-9 representations of 1, 3, 5, 7, ... (A031100); computed by
 *            direct scan
 * Range:     u8 n <= 52, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    for (idx_t m = 1; ; m += 2) {
        unsigned char digits[40];
        int i = 0;
        idx_t t = m;
        do {
            digits[i++] = (unsigned char)(t % 9);
            t /= 9;
        } while (t != 0);
        for (int k = i; k > 0; --k) {
            ++pos;
            if (digits[k - 1] == 1) {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
        }
    }
}
