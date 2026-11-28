/*
 * A031272  Position of n-th 2 in A031269.
 * https://oeis.org/A031272
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A031269, the
 *            concatenation of the base-5 expansions of F(2), F(3), F(4), ...
 *            (found by scanning the digits)
 * Range:     u8 n <= 4, u16 n <= 20, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    seq_t f_prev = 1;
    seq_t f_cur = 1;
    idx_t pos = 0;
    idx_t cnt = 0;
    while (true) {
        int digits[1024];
        int len = 0;
        seq_t tmp = f_cur;
        while (tmp != 0) {
            digits[len++] = (int)(tmp % 5);
            tmp /= 5;
        }
        for (int i = len - 1; i >= 0; i--) {
            pos++;
            if (digits[i] == 2) {
                cnt++;
                if (cnt == n) return (seq_t)pos;
            }
        }
        seq_t f_next = f_prev + f_cur;
        f_prev = f_cur;
        f_cur = f_next;
    }
}
