/*
 * A245677  Numerator of sum of fractions A182972(k) / A182973(k) such that
 *          A182972(k) + A182973(k) = n.
 * https://oeis.org/A245677
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, frac
 * Formula:   numerator of Sum p/q over reduced fractions p/q < 1 with p + q = n (exact)
 * Range:     u8 n <= 8, u16 n <= 12, u32 n <= 26, u64 n <= 46, u128 n <= 96,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

static uint64_t g64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

/* Sum of p/(n-p) over 0 < p < n - p with gcd(p, n-p) = 1 (exact) */
static void sumf(br *s, uint64_t n)
{
    br t = {{0}, {0}, 0};
    br_set_i64(s, 0, 1);
    for (uint64_t p = 1; 2 * p < n; p++)
        if (g64(p, n - p) == 1) { br_set_i64(&t, (int64_t)p, n - p); br_add(s, s, &t); }
    br_free(&t);
}

seq_t a(idx_t n)
{
    br s = {{0}, {0}, 0};
    sumf(&s, (uint64_t)n);
    seq_t v = br_num_seq(&s);
    br_free(&s);
    return v;
}
