/*
 * A030338  Length of n-th run of digit 2 in A003137.
 * https://oeis.org/A030338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 2 in A003137
 *            (base-3 Champernowne digits); found by scanning the digits in
 *            order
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
    int d[64];
    int len = 1;
    d[0] = 1; /* d[0] is the most significant trit */
    idx_t count = 0;
    idx_t run = 0;
    for (;;) {
        for (int i = 0; i < len; i++) {
            if (d[i] == 2) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return (seq_t)run;
                run = 0;
            }
        }
        /* increment the base-3 number */
        int i = len - 1;
        while (i >= 0 && d[i] == 2) {
            d[i] = 0;
            i--;
        }
        if (i >= 0) {
            d[i]++;
        } else {
            for (int j = len; j > 0; j--) d[j] = d[j - 1];
            d[0] = 1;
            d[1] = 0;
            len++;
            for (int j = 2; j < len; j++) d[j] = 0;
        }
    }
}
