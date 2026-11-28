/*
 * A037099  Sequence A037094 shown in octal.
 * https://oeis.org/A037099
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007094(A037094(n)), where A037094(n) = Sum_{i>=0}
 *            bit_i(Lucas(n+i)) * 2^i (Lucas(0)=2, Lucas(1)=1) and A007094
 *            reads the octal digits as a decimal number
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A037094_a(idx_t n)
{
    seq_t x = 2, y = 1;           /* Lucas(0), Lucas(1) */
    for (idx_t j = 0; j < n; ++j) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    /* x = Lucas(n), y = Lucas(n+1) */
    seq_t result = 0;
    seq_t p = 1;                  /* 2^i */
    idx_t i_max = 3 * n + 5;
    for (idx_t i = 0; i <= i_max; ++i) {
        if ((x / p) % 2 == 1)
            result += p;
        p = p * 2;
        if (p == 0)               /* past the width of seq_t */
            break;
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return result;
}

static seq_t A007094_a(seq_t m)
{
    seq_t result = 0;
    seq_t pw = 1;
    seq_t t = m;
    while (t > 0) {
        seq_t d = t % 8;
        result += d * pw;
        pw *= 10;
        t /= 8;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A007094_a(A037094_a(n));
}
