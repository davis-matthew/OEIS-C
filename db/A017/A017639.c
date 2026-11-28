/*
 * A017639  a(n) = (12*n + 9)^11.
 * https://oeis.org/A017639
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (12*n + 9)^11
 * Range:     u8 none, u16 none, u32 none, u64 n <= 3, u128 n <= 264,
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
    /* Compute base = 12*n + 9 as seq_t to avoid overflow in intermediate
       types, then use the provided big_pow helper to raise it to the
       power 11. */
    seq_t base = (seq_t)12 * n + 9;
    return ipow(base, 11);
}
