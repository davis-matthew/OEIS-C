/*
 * A162383  Duplicate of A123327.
 * https://oeis.org/A162383
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n^2 - A024916(n-1), where A024916(m) = Sum_{k=1..m}
 *            k*floor(m/k); a(1) = 1
 * Range:     i8 n <= 18, i16 n <= 18, i32 n <= 18, i64 n <= 18, i128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A024916_a(idx_t n)
{
    seq_t res = 0;
    for (idx_t k = 1; k <= n; ++k) {
        seq_t q = (seq_t)(n / k);
        res += ((seq_t)k) * q;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    return m * m - A024916_a(n - 1);
}
