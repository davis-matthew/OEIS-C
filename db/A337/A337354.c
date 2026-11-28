/*
 * A337354  a(n) is the numerator of Product_{i=0..n-1}
 *          (n-i)^((-1)^ceiling(i/2)).
 * https://oeis.org/A337354
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   numerator of Prod_{i=0..n-1} (n-i)^((-1)^ceiling(i/2)) (exact)
 * Range:     u8 n <= 10, u16 n <= 23, u32 n <= 36, u64 n <= 76, u128 n <= 153,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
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
    br p = {{0}, {0}, 0};
    br_set_i64(&p, 1, 1);
    for (uint64_t i = 0; i < N; i++) {
        uint64_t c = (i + 1) / 2;                  /* ceiling(i/2) */
        if (c & 1) br_mul_i64(&p, 1, N - i); else br_mul_i64(&p, (int64_t)(N - i), 1);
    }
    seq_t v = br_num_seq(&p);
    br_free(&p);
    return v;
}
