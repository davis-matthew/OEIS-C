/*
 * A030423  a(n)=(# 1's)-(# 0's) in first n terms of A030413.
 * https://oeis.org/A030423
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (# of digits 1) - (# of digits 0) among the first n
 *            base-4 digits of the concatenation of the base-4 expansions of
 *            F(2), F(3), F(4), ... (A030413)
 * Range:     u8 n <= 31, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static long long A030423_diff(idx_t n)
{
    idx_t pos = 0;
    long long bal = 0;
    seq_t f_prev = (seq_t)1;
    seq_t f_curr = (seq_t)2;

    for (;;) {
        unsigned char digits[8192];
        size_t len = 0;
        seq_t tmp = f_prev;
        if (tmp == (seq_t)0) {
            digits[0] = 0;
            len = 1;
        } else {
            while (tmp != (seq_t)0 && len < 8192) {
                digits[len++] = (unsigned char)(int)(long long)(tmp % (seq_t)4);
                tmp = tmp / (seq_t)4;
            }
        }
        for (size_t i = len; i > 0; --i) {
            unsigned char d = digits[i - 1];
            if (d == 1) bal++;
            else if (d == 0) bal--;
            ++pos;
            if (pos == n)
                return bal;
        }
        seq_t next = f_prev + f_curr;
        f_prev = f_curr;
        f_curr = next;
    }
}

seq_t a(idx_t n)
{
    return (seq_t)A030423_diff(n);
}
