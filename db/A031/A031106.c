/*
 * A031106  Position of n-th 5 in A031100.
 * https://oeis.org/A031106
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 5 in the digit string A031100
 *            (base-9 expansions of 1,3,5,7,... concatenated); computed by a
 *            linear scan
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
    idx_t pos = 0;
    idx_t cnt = 0;
    for (uint64_t m = 1; ; m += 2) {
        unsigned char d[48];
        int len = 0;
        uint64_t t = m;
        do {
            d[len++] = (unsigned char)(t % 9);
            t /= 9;
        } while (t != 0);
        for (int k = len; k > 0; --k) {
            ++pos;
            if (d[k - 1] == 5) {
                ++cnt;
                if (cnt == n)
                    return (seq_t)pos;
            }
        }
    }
    return (seq_t)0;
}
