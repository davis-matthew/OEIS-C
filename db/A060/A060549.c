/*
 * A060549  a(n) is the number of distinct patterns (modulo geometric
 *          D3-operations) with strict median-reflective (palindrome) symmetry
 *          (i.e., having no other symmetry) which can be formed by an
 *          equilateral triangular arrangement of closely packed black and
 *          white cells satisfying the local matching rule of...
 * https://oeis.org/A060549
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   not stated
 * Range:     u8 n <= 16, u16 n <= 32, u32 n <= 64, u64 n <= 128,
 *            u128 n <= 256, big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-22)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* a(n) = 2^ceil(n/2) - 2^(floor((n+3)/6) + d(n)), d(n) = 1 if n = 1 (mod 6),
   else 0. pow2 wraps modulo 2^w at a fixed width, so the difference is right
   whenever the term fits, including 2^w - 2^ep when ceil(n/2) = w. (The old
   code chose a branch by sizeof(seq_t); oeis_big is 16 bytes too, so the
   arbitrary-precision build took the 128-bit branch and returned -2^ep at
   n = 255, 256.) */
#include <stdint.h>
#include "../utils/pow2.h"

seq_t a(idx_t n)
{
    idx_t e1, ep;
    if (n < 1) return 0;
    e1 = (n + 1) / 2;                         /* ceil(n/2) */
    ep = (n + 3) / 6 + (n % 6 == 1 ? 1 : 0);  /* floor((n+3)/6) + d(n) */
    return pow2(e1) - pow2(ep);
}
