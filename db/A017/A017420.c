/*
 * A017420  a(n) = (11*n + 2)^8.
 * https://oeis.org/A017420
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (11*n + 2)^8
 * Range:     u8 none, u16 n <= 0, u32 n <= 1, u64 n <= 23, u128 n <= 5957,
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
    /* Convert index to seq_t and compute the base (11*n + 2) */
    seq_t base = (seq_t)11 * (seq_t)n + (seq_t)2;
    /* Raise it to the 8th power using the provided helper */
    return ipow(base, (seq_t)8);
}
