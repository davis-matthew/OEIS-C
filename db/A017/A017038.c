/*
 * A017038  a(n) = (7*n + 4)^10.
 * https://oeis.org/A017038
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (7*n + 4)^10
 * Range:     u8 none, u16 none, u32 n <= 0, u64 n <= 11, u128 n <= 1018,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/ipow_idx.h"

seq_t a(idx_t n)
{
    seq_t base = (seq_t)7 * (seq_t)n + (seq_t)4;
    return ipow_idx(base, (idx_t)10);
}
