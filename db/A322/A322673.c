/*
 * A322673  a(n) = numerator of Product_{d|n} (sigma(d)/d) where sigma(k) =
 *          the sum of the divisors of k (A000203).
 * https://oeis.org/A322673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   numerator of Prod_{d|n} sigma(d)/d (exact)
 * Range:     u8 n <= 7, u16 n <= 31, u32 n <= 99, u64 n <= 399,
 *            u128 n <= 1799, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

static uint64_t sigma(uint64_t m) { uint64_t s = 0; for (uint64_t d = 1; d * d <= m; d++) if (m % d == 0) { s += d; if (d * d != m) s += m / d; } return s; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    br p = {{0}, {0}, 0};
    br_set_i64(&p, 1, 1);
    for (uint64_t d = 1; d <= N; d++) if (N % d == 0) br_mul_i64(&p, (int64_t)sigma(d), d);
    seq_t v = br_num_seq(&p);
    br_free(&p);
    return v;
}
