/*
 * A255811  Rectangular array: row n gives the numerators in the positive
 *          convolutory n-th root of (1,1,1,...).
 * https://oeis.org/A255811
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, tabl, frac
 * Formula:   row r, column k >= 1: numerator of the coefficient of t^(k-1) in (1-t)^(-1/r),
 *            Prod_{j<k-1} (1 + j r)/(r (j+1)); antidiagonal d lists (r, k) = (d-k+1, k), k = d..1 (exact)
 * Range:     u8 n <= 37, u16 n <= 68, u32 n <= 125, u64 n <= 281,
 *            u128 n <= 708, big any n
 * Validated: full, pass, 1830 terms through n = 1830 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t pos = N - d * (d - 1) / 2;          /* 1..d */
    uint64_t k = d - pos + 1, r = d - k + 1;
    br c = {{0}, {0}, 0};
    br_set_i64(&c, 1, 1);
    for (uint64_t j = 0; j + 1 < k; j++) br_mul_i64(&c, (int64_t)(1 + j * r), r * (j + 1));
    seq_t v = br_num_seq(&c);
    br_free(&c);
    return v;
}
