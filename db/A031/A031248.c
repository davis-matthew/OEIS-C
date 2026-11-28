/*
 * A031248  a(n)=(# 1's)-(# 2's) in first n terms of A031235.
 * https://oeis.org/A031248
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} ([d(k)=1] - [d(k)=2]), where d(k) is the
 *            k-th term of A031235 (base-5 digits of 0,1,2,... each reversed,
 *            concatenated), skipping its leading 0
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
    if (n == 0) return 0;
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
    idx_t c1 = 0, c2 = 0;
    for (idx_t k = 1; k <= n; ++k) {
        unsigned v = A031235_digit(k);
        if (v == 1) c1++;
        else if (v == 2) c2++;
    }
    return (seq_t)(c1 - c2);
}
