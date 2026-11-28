/*
 * A249226  Denominators of constants A(a) related to the asymptotic LCM of
 *          arithmetic progressions a*n+b (a and b coprime).
 * https://oeis.org/A249226
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator of (n/phi(n)) Sum_{j<=n, gcd(j,n)=1} 1/j (exact)
 * Range:     u8 n <= 8, u16 n <= 12, u32 n <= 26, u64 n <= 46, u128 n <= 88,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

static uint64_t g64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, ph = 0;
    br s = {{0}, {0}, 0}, t = {{0}, {0}, 0};
    br_set_i64(&s, 0, 1);
    for (uint64_t j = 1; j <= N; j++) if (g64(j, N) == 1) { ph++; br_set_i64(&t, 1, j); br_add(&s, &s, &t); }
    br_mul_i64(&s, (int64_t)N, ph);
    seq_t v = br_den_seq(&s);
    br_free(&s); br_free(&t);
    return v;
}
