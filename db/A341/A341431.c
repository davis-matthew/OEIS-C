/*
 * A341431  a(n) is the numerator of the asymptotic density of numbers
 *          divisible by their last digit in base n.
 * https://oeis.org/A341431
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, base, frac, easy
 * Formula:   numerator of (1/n) Sum_{k=1..n-1} gcd(k,n)/k (exact)
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 26, u64 n <= 47, u128 n <= 97,
 *            big any n
 * Validated: full, pass, 2299 terms through n = 2300 (2026-11-26)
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
    uint64_t N = (uint64_t)n;
    br s = {{0}, {0}, 0}, t = {{0}, {0}, 0};
    br_set_i64(&s, 0, 1);
    for (uint64_t k = 1; k < N; k++) { br_set_i64(&t, (int64_t)g64(k, N), k); br_add(&s, &s, &t); }
    br_mul_i64(&s, 1, N);
    seq_t v = br_num_seq(&s);
    br_free(&s); br_free(&t);
    return v;
}
