/*
 * A030616  Length of n-th run of digit 4 in A030604.
 * https://oeis.org/A030616
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 4 in A030604
 *            (Fibonacci numbers written in base 6 and concatenated, starting
 *            with F(0)=0); computed by streaming the digits and counting runs
 * Range:     u8 n <= 4, u16 n <= 13, u32 n <= 40, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    seq_t fp = 0, fc = 1;
    idx_t count = 0;
    seq_t run = 0;
    for (;;) {
        unsigned char buf[600];
        int cnt = 0;
        seq_t v = fp;
        if (v == 0) {
            buf[cnt++] = 0;
        } else {
            while (v > 0 && cnt < 600) {
                buf[cnt++] = (unsigned char)(int)(v % 6);
                v = v / 6;
            }
        }
        for (int i = cnt - 1; i >= 0; --i) {
            if (buf[i] == 4) {
                run++;
            } else if (run > 0) {
                count++;
                if (count == n) return run;
                run = 0;
            }
        }
        seq_t nx = fp + fc;
        fp = fc;
        fc = nx;
    }
}
