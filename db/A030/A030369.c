/*
 * A030369  Length of n-th run of digit 1 in A030363.
 * https://oeis.org/A030369
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 1 in A030363
 *            (concatenated base-3 Fibonacci numbers F(2), F(3), ...);
 *            computed by streaming the digits
 * Range:     u8 n <= 11, u16 n <= 32, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    seq_t prev = 1;   /* F1 */
    seq_t curr = 1;   /* F2 */
    uint8_t buf[8192];
    idx_t count = 0;
    idx_t run = 0;

    for (;;) {
        seq_t v = curr;
        size_t len = 0;
        while (v > 0) {
            buf[len++] = (uint8_t)(int)(v % 3);
            v /= 3;
        }
        for (size_t i = len; i-- > 0;) {
            if (buf[i] == 1) {
                run++;
            } else {
                if (run > 0) {
                    count++;
                    if (count == n) return (seq_t)run;
                    run = 0;
                }
            }
        }
        seq_t next = prev + curr;
        prev = curr;
        curr = next;
    }
}
