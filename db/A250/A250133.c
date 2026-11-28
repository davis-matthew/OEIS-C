/*
 * A250133  Denominator of the harmonic mean of the first n composite numbers.
 * https://oeis.org/A250133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   denominator of n / Sum_{i<=n} 1/c_i, c_i the i-th composite (exact)
 * Range:     u8 n <= 4, u16 n <= 14, u32 n <= 27, u64 n <= 58, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    static br S = {{0}, {0}, 0};
    static uint64_t at = 0, c = 3;
    br t = {{0}, {0}, 0};
    if (!at || (uint64_t)n < at) { br_set_i64(&S, 0, 1); at = 0; c = 3; }
    while (at < (uint64_t)n) {
        for (;;) {                               /* next composite */
            c++;
            int pr = 1;
            for (uint64_t q = 2; q * q <= c; q++) if (c % q == 0) { pr = 0; break; }
            if (!pr) break;
        }
        br_set_i64(&t, 1, c); br_add(&S, &S, &t); at++;
    }
    br_set_i64(&t, (int64_t)n, 1);
    br h = {{0}, {0}, 0};                        /* h = n / S */
    bn_copy(&h.num, &S.den); bn_copy(&h.den, &S.num); h.neg = 0;
    br_mul(&h, &h, &t);
    seq_t v = br_den_seq(&h);
    br_free(&t); br_free(&h);
    return v;
}
