/*
 * A017278  a(n) = (10*n)^10.
 * https://oeis.org/A017278
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (10*n)^10
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 0, u64 n <= 8, u128 n <= 500,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-20)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/ipow_idx.h"

seq_t a(idx_t n)
{
    seq_t base = ((seq_t)n) * ((seq_t)10);
    return ipow_idx(base, (idx_t)10);
}
