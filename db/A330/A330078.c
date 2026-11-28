/*
 * A330078  a(n) = denominator of Sum_{1 <= i < j <= d(n)} 1/(d_j - d_i), sum
 *          over ordered pairs of divisors of n, where d(n) is the number of
 *          divisors of n.
 * https://oeis.org/A330078
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   denominator of Sum_{i<j} 1/(d_j - d_i) over pairs of divisors of n (exact)
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 59, u64 n <= 179, u128 n <= 659,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, dv[4096], c = 0;
    for (uint64_t d = 1; d <= N; d++) if (N % d == 0) dv[c++] = d;
    br s = {{0}, {0}, 0}, t = {{0}, {0}, 0};
    br_set_i64(&s, 0, 1);
    for (uint64_t i = 0; i < c; i++)
        for (uint64_t j = i + 1; j < c; j++) { br_set_i64(&t, 1, dv[j] - dv[i]); br_add(&s, &s, &t); }
    seq_t v = br_den_seq(&s);
    br_free(&s); br_free(&t);
    return v;
}
