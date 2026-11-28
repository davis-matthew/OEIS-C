/*
 * A093762  Numerators of 1-2*HarmonicNumber(n)/(n+1).
 * https://oeis.org/A093762
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of 1 - 2 H(n)/(n+1), H(n) the n-th harmonic number (exact)
 * Range:     u8 n <= 7, u16 n <= 10, u32 n <= 24, u64 n <= 43, u128 n <= 88,
 *            big any n
 * Validated: full, pass, 2296 terms through n = 2296 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    static br H = {{0}, {0}, 0};
    static uint64_t at = 0;
    br t = {{0}, {0}, 0};
    if (!at || (uint64_t)n < at) { br_set_i64(&H, 1, 1); at = 1; }
    while (at < (uint64_t)n) { at++; br_set_i64(&t, 1, at); br_add(&H, &H, &t); }
    br_copy(&t, &H);
    br_mul_i64(&t, -2, (uint64_t)n + 1);
    br one = {{0}, {0}, 0};
    br_set_i64(&one, 1, 1);
    br_add(&t, &t, &one);
    seq_t v = br_num_seq(&t);
    br_free(&t); br_free(&one);
    return v;
}
