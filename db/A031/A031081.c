/*
 * A031081  Position of n-th 4 in A031076.
 * https://oeis.org/A031081
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the base-9 Champernowne
 *            digit string A031076; computed by scanning the base-9 digits of
 *            1, 2, 3,
 * Range:     u8 n <= 22, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t cnt = 0;
    uint64_t pos = 0;
    for (uint64_t k = 1; ; ++k) {
        unsigned char buf[40];
        int L = 0;
        uint64_t t = k;
        while (t > 0) {
            buf[L++] = (unsigned char)(t % 9);
            t /= 9;
        }
        for (int i = L - 1; i >= 0; --i) {
            ++pos;
            if (buf[i] == 4) {
                ++cnt;
                if (cnt == (uint64_t)n) return (seq_t)pos;
            }
        }
    }
}
