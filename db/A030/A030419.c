/*
 * A030419  Length of n-th run of digit 0 in A030413.
 * https://oeis.org/A030419
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of 0's in the
 *            concatenation of base-4 representations of F(2), F(3), ...
 *            (A030413); runs never cross Fibonacci boundaries since each
 *            representation starts with a nonzero digit. Computed by scanning
 * Range:     u8 n <= 5, u16 n <= 18, u32 n <= 67, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t f_prev = (seq_t)1;
    seq_t f_curr = (seq_t)2;
    static uint8_t digits[16384];

    while (1) {
        size_t len = 0;
        seq_t tmp = f_prev;
        while (tmp != (seq_t)0) {
            if (len >= sizeof(digits)) break;
            digits[len++] = (uint8_t)(long long)(tmp % (seq_t)4);
            tmp = tmp / (seq_t)4;
        }

        size_t run = 0;
        for (size_t i = len; i-- > 0;) {
            if (digits[i] == 0) {
                run++;
            } else {
                if (run > 0) {
                    count++;
                    if (count == n) return (seq_t)run;
                    run = 0;
                }
            }
        }
        if (run > 0) {
            count++;
            if (count == n) return (seq_t)run;
        }

        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
}
