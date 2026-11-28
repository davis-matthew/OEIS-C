/*
 * A031025  Position of n-th 6 in A031018.
 * https://oeis.org/A031025
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 6 in the concatenation of the
 *            base-7 representations of 1, 3, 5, 7, ... (A031018); computed by
 *            a direct scan
 * Range:     u8 n <= 23, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t pos = 0, cnt = 0;
    for (uint64_t k = 1;; k += 2) {
        int d[40];
        int L = 0;
        uint64_t x = k;
        uint64_t sixes = 0;
        do {
            d[L] = (int)(x % 7);
            if (d[L] == 6) sixes++;
            x /= 7;
            L++;
        } while (x > 0);
        if (cnt + sixes >= (uint64_t)n) {
            for (int i = L - 1; i >= 0; --i) {
                pos++;
                if (d[i] == 6) {
                    cnt++;
                    if (cnt == (uint64_t)n) return (seq_t)pos;
                }
            }
        }
        pos += (uint64_t)L;
        cnt += sixes;
    }
}
