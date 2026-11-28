/*
 * A031284  a(n)=(# 3's)-(# 4's) in first n terms of A031269.
 * https://oeis.org/A031284
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (# of 3's) - (# of 4's) among the first n base-5 digits
 *            of the concatenation of F(2), F(3), F(4), ... written in base 5
 *            (A031269)
 * Range:     i8 n <= 22, i16 n <= 76, i32 n <= 76, i64 n <= 76, i128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A031284_a(idx_t n) {
    seq_t f_prev = 1, f_cur = 1;
    idx_t remaining = n;
    seq_t res = 0;
    while (remaining > 0) {
        idx_t len = 0;
        seq_t t = f_cur;
        while (t != 0) { len++; t /= 5; }
        if (len == 0) len = 1;
        idx_t take = remaining < len ? remaining : len; /* leading digits to take */
        idx_t skip = len - take;                        /* low digits to skip */
        t = f_cur;
        idx_t i = 0;
        while (t != 0) {
            if (i >= skip) {
                seq_t d = t % 5;
                if (d == 3) res++;
                else if (d == 4) res--;
            }
            t /= 5;
            i++;
        }
        remaining -= take;
        seq_t nx = f_prev + f_cur;
        f_prev = f_cur;
        f_cur = nx;
    }
    return res;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    return A031284_a(n);
}
