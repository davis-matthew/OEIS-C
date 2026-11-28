/*
 * A225761  Numerators of the sums of reciprocals of the Collatz (3x+1)
 *          sequence beginning with n and stopping at 1.
 * https://oeis.org/A225761
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   numerator of Sum 1/x over the Collatz trajectory of n (exact)
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 26, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

/* Sum of 1/x over the Collatz trajectory from n down to 1 (exact rationals) */
static void collatz_sum(br *s, uint64_t n)
{
    br t = {{0}, {0}, 0};
    br_set_i64(s, 0, 1);
    for (uint64_t x = n;; x = (x & 1) ? 3 * x + 1 : x / 2) {
        br_set_i64(&t, 1, x);
        br_add(s, s, &t);
        if (x == 1) break;
    }
    br_free(&t);
}

seq_t a(idx_t n)
{
    br s = {{0}, {0}, 0};
    collatz_sum(&s, (uint64_t)n);
    seq_t v = br_num_seq(&s);
    br_free(&s);
    return v;
}
