/*
 * A265710  a(n) = denominator of Sum_{d|n} 1/sigma(d).
 * https://oeis.org/A265710
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   denominator of Sum_{d|n} 1/sigma(d) (exact)
 * Range:     u8 n <= 15, u16 n <= 63, u32 n <= 511, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

static uint64_t sigma(uint64_t m)
{
    uint64_t s = 0;
    for (uint64_t d = 1; d * d <= m; d++) if (m % d == 0) { s += d; if (d * d != m) s += m / d; }
    return s;
}

static void sumsig(br *s, uint64_t n)      /* Sum_{d|n} 1/sigma(d), exact */
{
    br t = {{0}, {0}, 0};
    br_set_i64(s, 0, 1);
    for (uint64_t d = 1; d <= n; d++) if (n % d == 0) { br_set_i64(&t, 1, sigma(d)); br_add(s, s, &t); }
    br_free(&t);
}

seq_t a(idx_t n)
{
    br s = {{0}, {0}, 0};
    sumsig(&s, (uint64_t)n);
    seq_t v = br_den_seq(&s);
    br_free(&s);
    return v;
}
