/*
 * A030359  Length of n-th run of digit 1 in A030353.
 * https://oeis.org/A030359
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 1 in A030353
 *            (concatenated base-3 digits of 1,3,5,7,...); computed by
 *            streaming the digits and counting runs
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
    idx_t count = 0;
    unsigned run = 0;
    for (;;) {
        int dg[44];
        int len = 0;
        uint64_t t = m;
        while (t > 0) {
            dg[len++] = (int)(t % 3);
            t /= 3;
        }
        for (int i = len - 1; i >= 0; --i) {
            if (dg[i] == 1) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        m += 2;
    }
}
