/*
 * A030620  a(n)=(# 3's)-(# 4's) in first n terms of A030604.
 * https://oeis.org/A030620
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (#3's) - (#4's) among the first n digits of the base-6
 *            Fibonacci concatenation F(2),F(3),... (digits of A030604 from
 *            index 2 on)
 * Range:     i8 n <= 18, i16 n <= 77, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n)
{
    idx_t remaining = n;
    seq_t total = 0;
    seq_t f = 1, g = 2; /* F(2), F(3) */
    while (remaining > 0) {
        seq_t x = f;
        seq_t p = 1;
        while (p <= x / 6) p *= 6;
        while (p > 0 && remaining > 0) {
            seq_t d = x / p;
            x = x % p;
            p = p / 6;
            if (d == 3) total++;
            else if (d == 4) total--;
            remaining--;
        }
        if (remaining > 0) {
            seq_t nx = f + g;
            f = g;
            g = nx;
        }
    }
    return total;
}
