/*
 * A030425  (# 2's)-(# 3's) in first n terms of A030413.
 * https://oeis.org/A030425
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (number of 2's) - (number of 3's) among the first n
 *            digits of A030413, the base-4 representations of F(2), F(3), ...
 *            concatenated
 * Range:     u8 n <= 31, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static seq_t A030425_digits_diff(idx_t n)
{
    static uint8_t digits[1 << 16];
    idx_t pos = 0;
    long long c2 = 0, c3 = 0;
    seq_t f_prev = (seq_t)1;
    seq_t f_curr = (seq_t)2;

    while (pos < n) {
        size_t len = 0;
        seq_t tmp = f_prev;
        if (tmp == (seq_t)0) {
            digits[len++] = 0;
        } else {
            while (tmp != (seq_t)0 && len < sizeof(digits)) {
                digits[len++] = (uint8_t)(tmp % (seq_t)4);
                tmp = tmp / (seq_t)4;
            }
        }
        idx_t remaining = n - pos;
        size_t take = (idx_t)len < remaining ? len : (size_t)remaining;
        for (size_t k = 0; k < take; ++k) {
            uint8_t d = digits[len - 1 - k];
            if (d == 2) ++c2;
            else if (d == 3) ++c3;
        }
        pos += (idx_t)take;

        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
    return (seq_t)(c2 - c3);
}

seq_t a(idx_t n)
{
    return A030425_digits_diff(n);
}
