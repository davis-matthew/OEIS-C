/*
 * A030410  Length of n-th run of digit 3 in A030401.
 * https://oeis.org/A030410
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of n-th maximal run of digit 3 in the
 *            concatenation of base-4 representations of 1,3,5,7,...
 *            (A030401); computed by scanning the digit stream
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = 1;
    uint64_t runs = 0;
    uint64_t cur = 0;
    for (;; m += 2) {
        int d[64];
        int len = 0;
        uint64_t t = m;
        while (t > 0) {
            d[len++] = (int)(t & 3);
            t >>= 2;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (d[i] == 3) {
                cur++;
            } else if (cur > 0) {
                runs++;
                if (runs == (uint64_t)n)
                    return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
