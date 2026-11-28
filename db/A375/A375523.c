/*
 * A375523  a(n) = numerator of Sum_{i=1..n} 1/A171397(i).
 * https://oeis.org/A375523
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = numerator of Sum_{i=1..n} 1/A171397(i), A171397(i) = decimal digits of i read in
 *            base 11 (exact rational sum)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 20, u64 n <= 42, u128 n <= 80,
 *            big any n
 * Validated: full, pass, 2082 terms through n = 2082 (2026-11-26)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bigrat.h"

seq_t a(idx_t n)
{
    br s = {0}, t = {0}, u = {0};
    br_set_i64(&s, 0, 1);
    for (uint64_t i = 1; i <= (uint64_t)n; i++) {
        uint64_t d = 0, pw = 1;
        for (uint64_t x = i; x; x /= 10) { d += (x % 10) * pw; pw *= 11; }
        br_set_i64(&t, 1, d);
        br_add(&u, &s, &t);
        br_copy(&s, &u);
    }
    seq_t res = br_num_seq(&s);
    br_free(&s); br_free(&t); br_free(&u);
    return res;
}
