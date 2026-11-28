/*
 * A030422  Length of n-th run of digit 3 in A030413.
 * https://oeis.org/A030422
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 3 in the
 *            concatenation of base-4 representations of F(2), F(3), F(4), ...
 *            (A030413); computed by scanning the digit stream
 * Range:     u8 n <= 6, u16 n <= 19, u32 n <= 85, u64 n <= 90, u128 n <= 90,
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
    static uint8_t digits[16384];
    idx_t count = 0;
    idx_t run = 0;
    seq_t f_prev = (seq_t)1;
    seq_t f_curr = (seq_t)2;

    while (1) {
        size_t len = 0;
        seq_t tmp = f_prev;
        if (tmp == (seq_t)0) {
            digits[len++] = 0;
        } else {
            while (tmp != (seq_t)0 && len < sizeof(digits)) {
                digits[len++] = (uint8_t)(long long)(tmp % (seq_t)4);
                tmp = tmp / (seq_t)4;
            }
        }
        for (size_t i = len; i > 0; --i) {
            uint8_t d = digits[i - 1];
            if (d == 3) {
                ++run;
            } else if (run > 0) {
                ++count;
                if (count == n)
                    return (seq_t)run;
                run = 0;
            }
        }
        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
}
