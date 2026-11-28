/*
 * A017196  a(n) = (9*n + 2)^12.
 * https://oeis.org/A017196
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (9*n + 2)^12
 * Range:     u8 none, u16 n <= 0, u32 n <= 0, u64 n <= 4, u128 n <= 180,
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
    /* Compute base = 9*n + 2 */
    seq_t base = 9 * (seq_t)n + 2;
    /* Raise to the 12th power */
    return ipow(base, (seq_t)12);
}
