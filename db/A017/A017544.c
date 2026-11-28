/*
 * A017544  a(n) = (12*n + 1)^12.
 * https://oeis.org/A017544
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (12*n + 1)^12
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 0, u64 n <= 3, u128 n <= 135,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"

seq_t a(idx_t n)
{
    seq_t base = (seq_t)n;
    base *= (seq_t)12;
    base += (seq_t)1;
    return ipow(base, (seq_t)12);
}
