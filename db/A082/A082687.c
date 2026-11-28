/*
 * A082687  Numerator of Sum_{k=1..n} 1/(n+k).
 * https://oeis.org/A082687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  frac, nonn, easy, changed
 * Formula:   a(n) = numerator of Sum_{k=1..n} 1/(n+k) (exact rationals)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 12, u64 n <= 23, u128 n <= 48,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    br s = {{0}, {0}, 0}, t = {{0}, {0}, 0};
    br_set_i64(&s, 0, 1);
    for (uint64_t k = 1; k <= N; k++) { br_set_i64(&t, 1, N + k); br_add(&s, &s, &t); }
    seq_t v = br_num_seq(&s);
    br_free(&s); br_free(&t);
    return v;
}
