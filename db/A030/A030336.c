/*
 * A030336  Length of n-th run of digit 0 in A003137.
 * https://oeis.org/A030336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   concatenate 1, 2, 3, ... written in base 3 (A003137); scan the
 *            digits from most significant to least and return the length of
 *            the n-th maximal run of 0s (runs cannot span two numbers because
 *            every number starts with a nonzero digit)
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
    idx_t cnt = 0;
    for (idx_t m = 1;; m++) {
        int d[64];
        int len = 0;
        idx_t t = m;
        while (t > 0) {
            d[len++] = (int)(t % 3);
            t /= 3;
        }
        idx_t run = 0;
        for (int i = len - 1; i >= 0; i--) {
            if (d[i] == 0) {
                run++;
            } else if (run > 0) {
                cnt++;
                if (cnt == n) return (seq_t)run;
                run = 0;
            }
        }
        if (run > 0) {
            /* trailing zeros end here: next number starts with a nonzero digit */
            cnt++;
            if (cnt == n) return (seq_t)run;
        }
    }
}
