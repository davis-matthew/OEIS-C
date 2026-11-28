/*
 * A017252  a(n) = (9*n + 7)^8.
 * https://oeis.org/A017252
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (9*n + 7)^8
 * Range:     u8 none, u16 none, u32 n <= 0, u64 n <= 27, u128 n <= 7280,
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
    seq_t base = ((seq_t)9 * n) + 7;
    return ipow(base, (seq_t)8);
}
