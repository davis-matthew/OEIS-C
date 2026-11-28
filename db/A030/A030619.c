/*
 * A030619  a(n) = (# 2's)-(# 3's) in first n terms of A030604.
 * https://oeis.org/A030619
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (#2's) - (#3's) among the first n digits of the Fibonacci
 *            numbers 1,2,3,5,8,13,... written in base 6 and concatenated
 *            (A030604); computed directly
 * Range:     i8 n <= 18, i16 n <= 79, i32 n <= 89, i64 n <= 89, i128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t fp = 1, fc = 2;
    seq_t res = 0;
    idx_t rem = n;
    size_t cap = 64;
    unsigned char *buf = (unsigned char *)malloc(cap);
    if (!buf) return 0;
    while (rem > 0) {
        size_t len = 0;
        seq_t t = fp;
        while (t > 0) {
            if (len == cap) {
                cap *= 2;
                unsigned char *nb = (unsigned char *)realloc(buf, cap);
                if (!nb) { free(buf); return 0; }
                buf = nb;
            }
            buf[len++] = (unsigned char)(long long)(t % 6);
            t = t / 6;
        }
        for (size_t i = len; i > 0 && rem > 0; --i, --rem) {
            unsigned char d = buf[i - 1];
            if (d == 2) res++;
            else if (d == 3) res--;
        }
        seq_t nx = fp + fc;
        fp = fc;
        fc = nx;
    }
    free(buf);
    return res;
}
