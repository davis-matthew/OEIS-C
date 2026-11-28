/*
 * A017052  a(n) = (7*n + 5)^12.
 * https://oeis.org/A017052
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (7*n + 5)^12
 * Range:     u8 none, u16 none, u32 n <= 0, u64 n <= 5, u128 n <= 231,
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
    seq_t base = ((seq_t)n * (seq_t)7) + (seq_t)5;
    return ipow(base, (seq_t)12);
}
