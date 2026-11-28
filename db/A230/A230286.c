/*
 * A230286  a(n) = A016052(n)/3.
 * https://oeis.org/A230286
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A016052(n)/3, i.e. a(1) = 1; a(n+1) = a(n) +
 *            digit_sum(3*a(n))/3
 * Range:     u8 n <= 32, u16 n <= 3280, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   digit_sum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/digit_sum.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    seq_t val = (seq_t)3;   /* A016052(1) */
    for (idx_t i = 2; i <= n; ++i) {
        val += digit_sum(val);
    }
    return val / 3;
}
