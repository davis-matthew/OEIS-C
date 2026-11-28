/*
 * A030306  Length of n-th run of 1's in A030302.
 * https://oeis.org/A030306
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th maximal run of 1's in the concatenated
 *            binary expansions of 1,2,3,... (A030302); computed by scanning
 *            the bit stream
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
    if (n == 0) return 0;
    idx_t runs = 0;
    idx_t run = 0;
    uint64_t k = 1;
    for (;; ++k) {
        int len = 0;
        uint64_t t = k;
        while (t) { ++len; t >>= 1; }
        for (int i = len - 1; i >= 0; --i) {
            if ((k >> i) & 1) {
                ++run;
            } else if (run > 0) {
                ++runs;
                if (runs == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
