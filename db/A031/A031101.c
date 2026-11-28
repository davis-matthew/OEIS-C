/*
 * A031101  Position of n-th 0 in A031100.
 * https://oeis.org/A031101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 0 in the concatenation of
 *            base-9 representations of 1,3,5,7,... (A031100); found by direct
 *            scan
 * Range:     u8 n <= 20, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t pos = 0;
    idx_t zeros = 0;
    for (uint64_t m = 1; ; m += 2) {
        unsigned char digits[40];
        int i = 0;
        uint64_t t = m;
        do {
            digits[i++] = (unsigned char)(t % 9);
            t /= 9;
        } while (t != 0);
        for (int k = i; k > 0; --k) {
            ++pos;
            if (digits[k - 1] == 0) {
                ++zeros;
                if (zeros == n)
                    return (seq_t)pos;
            }
        }
    }
}
