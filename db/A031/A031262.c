/*
 * A031262  Length of n-th run of digit 2 in A031253.
 * https://oeis.org/A031262
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in A031253
 *            (digits of base-5 odd numbers 1,3,5,... concatenated); computed
 *            by streaming the digits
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
    idx_t cnt = 0;
    idx_t run = 0;
    for (uint64_t odd = 1; ; odd += 2) {
        uint64_t p = 1;
        while (p <= odd / 5) p *= 5;
        while (p > 0) {
            uint64_t d = (odd / p) % 5;
            p /= 5;
            if (d == 2) {
                run++;
            } else if (run > 0) {
                cnt++;
                if (cnt == n) return (seq_t)run;
                run = 0;
            }
        }
    }
}
