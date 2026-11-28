/*
 * A030337  Length of n-th run of digit 1 in A003137.
 * https://oeis.org/A030337
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of n-th maximal run of digit 1 in the base-3
 *            Champernowne digits (A003137); computed by direct simulation
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t run = 0;
    idx_t k = 1;
    for (;;) {
        int d[64];
        int len = 0;
        idx_t t = k;
        while (t > 0) {
            d[len++] = (int)(t % 3);
            t /= 3;
        }
        for (int i = len - 1; i >= 0; i--) {
            if (d[i] == 1) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        k++;
    }
}
