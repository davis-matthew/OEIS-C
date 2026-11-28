/*
 * A030380  Length of n-th run of digit 1 in A030373.
 * https://oeis.org/A030380
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 1 in the base-4
 *            concatenation of 1,2,3,... (A030373); computed by direct scan
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t run = 0;
    idx_t cnt = 0;
    for (uint64_t k = 1;; k++) {
        uint64_t p = 1;
        while (p * 4 <= k) p *= 4;
        for (; p > 0; p /= 4) {
            uint64_t d = (k / p) % 4;
            if (d == 1) {
                run++;
            } else if (run > 0) {
                cnt++;
                if (cnt == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
