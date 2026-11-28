/*
 * A030420  Length of n-th run of digit 1 in A030413.
 * https://oeis.org/A030420
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 1 in the
 *            concatenation of base-4 representations of Fibonacci numbers
 *            F(2), F(3), ... (A030413); computed by scanning the digit stream
 * Range:     u8 n <= 7, u16 n <= 23, u32 n <= 88, u64 n <= 90, u128 n <= 90,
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
    idx_t cnt = 0;
    idx_t run = 0;
    seq_t f_prev = (seq_t)1;
    seq_t f_curr = (seq_t)2;

    while (1) {
        uint8_t digits[16384];
        size_t len = 0;
        seq_t tmp = f_prev;
        if (tmp == (seq_t)0) {
            digits[len++] = 0;
        } else {
            while (tmp != (seq_t)0) {
                digits[len++] = (uint8_t)(tmp % (seq_t)4);
                tmp = tmp / (seq_t)4;
            }
        }
        for (size_t i = len; i-- > 0;) {
            if (digits[i] == 1) {
                ++run;
            } else if (run > 0) {
                ++cnt;
                if (cnt == n)
                    return (seq_t)run;
                run = 0;
            }
        }
        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
}
