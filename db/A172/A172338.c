/*
 * A172338  a(n) = floor(n*(sqrt(5)+sqrt(3))).
 * https://oeis.org/A172338
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, easy
 * Formula:   a(n) = floor(n*(sqrt(5)+sqrt(3))) = 3n + floor(n*b), b =
 *            sqrt(5)+sqrt(3)-3, the floor taken exactly from a convergent of
 *            b with denominator near 2^64
 * Range:     u8 n <= 64, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    /* sqrt(5)+sqrt(3)-3 ~ 12615162689175896624 / 13030593852469379537 (it is smaller) */
    uint64_t f = beatty_u64((uint64_t)n, 12615162689175896624ULL, 13030593852469379537ULL, 0);
    return (seq_t)3 * (seq_t)n + (seq_t)f;
}
