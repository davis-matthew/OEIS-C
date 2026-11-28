/*
 * A173797  Partial sums of A046065.
 * https://oeis.org/A173797
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{j=0..n} A046065(j), where A046065(j) = j^(j+2) -
 *            (j+2)^j
 * Range:     i8 n <= 3, i16 n <= 4, i32 n <= 8, i64 n <= 14, i128 n <= 25,
 *            big any n
 * Validated: full, pass, 351 terms through n = 350 (2026-11-26)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"

static seq_t A046065_a(idx_t n)
{
    seq_t nn    = (seq_t)n;
    seq_t n2    = (seq_t)(n + 2);
    seq_t term1 = ipow(nn, n2);
    seq_t term2 = ipow(n2, nn);
    return term1 - term2;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t j;
    for (j = 0; j <= n; j++) {
        s += A046065_a(j);
    }
    return s;
}
