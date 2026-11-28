/*
 * A305700  a(n) is the numerator of Sum_{primes p < n} 1/(n-p).
 * https://oeis.org/A305700
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   numerator of Sum_{primes p < n} 1/(n-p) (exact)
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 29, u64 n <= 59, u128 n <= 119,
 *            big any n
 * Validated: full, pass, 3569 terms through n = 3569 (2026-11-25)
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
    for (uint64_t p = 2; p < N; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (pr) { br_set_i64(&t, 1, N - p); br_add(&s, &s, &t); }
    }
    seq_t v = br_num_seq(&s);
    br_free(&s); br_free(&t);
    return v;
}
