/*
 * A122230  a(n) = A007088(A122229(n)).
 * https://oeis.org/A122230
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007088(A122229(n)); A122229(0)=0, A122229(n) = (9*4^n -
 *            (n odd ? 16 : 24))/10 for n >= 1; A007088(m) writes the binary
 *            digits of m as a decimal number
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 5, u64 n <= 10, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/pow2.h"

static seq_t A122229_a(idx_t n)
{
    if (n == 0) return 0;
    seq_t pow4 = pow2((idx_t)(2 * n));
    seq_t num = pow4 * 9;
    seq_t sub = (n & 1) ? (seq_t)16 : (seq_t)24;
    return (num - sub) / (seq_t)10;
}

static seq_t A007088_a(seq_t m)
{
    seq_t result = 0;
    seq_t p10 = 1;
    while (m > 0) {
        if ((m & 1) != 0) {
            result += p10;
        }
        m >>= 1;
        p10 *= 10;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A007088_a(A122229_a(n));
}
