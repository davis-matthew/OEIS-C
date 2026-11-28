/*
 * A282501  Numerator of Sum_{i = 1..n} (if(isprime(i), 0, 1/i)).
 * https://oeis.org/A282501
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   numerator of Sum_{i<=n, i not prime} 1/i (exact)
 * Range:     u8 n <= 9, u16 n <= 24, u32 n <= 41, u64 n <= 81, u128 n <= 165,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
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
    static uint64_t at = 0;
    br t = {{0}, {0}, 0};
    if (!at || (uint64_t)n < at) { br_set_i64(&S, 0, 1); at = 0; }
    while (at < (uint64_t)n) {
        at++;
        int pr = at >= 2;
        for (uint64_t q = 2; q * q <= at && pr; q++) if (at % q == 0) pr = 0;
        if (!pr) { br_set_i64(&t, 1, at); br_add(&S, &S, &t); }
    }
    br_free(&t);
    return br_num_seq(&S);
}
