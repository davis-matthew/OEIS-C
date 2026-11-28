/*
 * A016962  a(n) = (6*n + 4)^6.
 * https://oeis.org/A016962
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (6*n + 4)^6
 * Range:     u8 none, u16 n <= 0, u32 n <= 6, u64 n <= 270, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-20)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"

seq_t a(idx_t n)
{
    seq_t base = (seq_t)6 * (seq_t)n + (seq_t)4;
    return ipow(base, (seq_t)6);
}
