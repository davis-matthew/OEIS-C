/*
 * A030381  Length of n-th run of digit 2 in A030373.
 * https://oeis.org/A030381
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of n-th maximal run of digit 2 in the base-4
 *            Champernowne digit string A030373 (found by scanning the
 *            concatenated digits)
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t count = 0;
    unsigned long long cur = 0;
    for (unsigned long long m = 1;; ++m) {
        unsigned long long p = 1;
        while (p <= m / 4) p *= 4;
        for (; p > 0; p /= 4) {
            unsigned d = (unsigned)((m / p) % 4);
            if (d == 2) {
                ++cur;
            } else if (cur > 0) {
                ++count;
                if (count == n) return (seq_t)cur;
                cur = 0;
            }
        }
    }
}
