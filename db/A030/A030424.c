/*
 * A030424  (# 1's)-(# 2's) in first n terms of A030413.
 * https://oeis.org/A030424
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{digits equal to 1} - #{digits equal to 2} among the
 *            first n digits of A030413 (base-4 digits of F(2),F(3),F(4),...
 *            concatenated)
 * Range:     u8 n <= 31, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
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
    idx_t pos = 0;
    long long diff = 0;
    seq_t fp = (seq_t)1;
    seq_t fc = (seq_t)2;

    while (pos < n) {
        uint8_t digits[8192];
        size_t len = 0;
        seq_t tmp = fp;
        while (tmp != (seq_t)0 && len < 8192) {
            digits[len++] = (uint8_t)(tmp % (seq_t)4);
            tmp = tmp / (seq_t)4;
        }
        if (len == 0) {
            digits[0] = 0;
            len = 1;
        }
        for (size_t i = len; i > 0 && pos < n; --i) {
            uint8_t d = digits[i - 1];
            ++pos;
            if (d == 1) ++diff;
            else if (d == 2) --diff;
        }
        seq_t nx = fp + fc;
        fp = fc;
        fc = nx;
    }
    return (seq_t)diff;
}
