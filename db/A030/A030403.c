/*
 * A030403  Position of n-th 1 in A030401.
 * https://oeis.org/A030403
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the concatenation of the
 *            base-4 representations of 1,3,5,7,... (A030401); computed by
 *            scanning the digit stream
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t pos = 0;
    uint64_t cnt = 0;
    uint64_t m;
    for (m = 1;; m += 2) {
        unsigned digs[40];
        int len = 0;
        uint64_t t = m;
        while (t > 0) {
            digs[len++] = (unsigned)(t & 3u);
            t >>= 2;
        }
        int i;
        for (i = len - 1; i >= 0; --i) {
            ++pos;
            if (digs[i] == 1u) {
                ++cnt;
                if (cnt == (uint64_t)n)
                    return (seq_t)pos;
            }
        }
    }
}
