/*
 * A031247  a(n)=(# 1's)-(# 0's) in first n terms of A031235.
 * https://oeis.org/A031247
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} ([A031235(i)=1] - [A031235(i)=0]), where
 *            A031235 = digits of 1,2,3,... in base 5, each number's digits
 *            reversed, concatenated
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static unsigned A031235_digit(idx_t n)
{
    idx_t rem = n - 1;
    idx_t d = 0, start = 1, powd = 1;
    while (1) {
        idx_t powd1 = powd * 5;
        idx_t count = powd1 - powd;
        idx_t digits = count * (d + 1);
        if (rem < digits) break;
        rem -= digits;
        d += 1;
        start = powd1;
        powd = powd1;
    }
    idx_t offset = rem / (d + 1);
    idx_t p = rem % (d + 1);
    idx_t m = start + offset;
    idx_t powp = 1;
    for (idx_t i = 0; i < p; ++i) powp *= 5;
    return (unsigned)((m / powp) % 5);
}

seq_t a(idx_t n)
{
    idx_t ones = 0, zeros = 0;
    for (idx_t i = 1; i <= n; ++i) {
        unsigned dg = A031235_digit(i);
        if (dg == 1) ones++;
        else if (dg == 0) zeros++;
    }
    return (seq_t)ones - (seq_t)zeros;
}
