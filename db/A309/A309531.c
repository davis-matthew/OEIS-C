/*
 * A309531  a(n) = Sum_{k=2..n} (-1)^k * A240236(n, k).
 * https://oeis.org/A309531
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = Sum_{k=2..n} (-1)^k * s_k(n), where s_k(n) is the sum of
 *            the digits of n in base k (A240236(n,k))
 * Range:     i8 n <= 143, i16 n <= 1000, i32 n <= 1000, i64 n <= 1000,
 *            i128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t total = 0;
    if (n < 2) return total;
    for (idx_t k = 2; k <= n; k++) {
        idx_t v = n;
        idx_t s = 0;
        while (v > 0) {
            s += v % k;
            v /= k;
        }
        if (k & 1) total -= (seq_t)s;
        else       total += (seq_t)s;
    }
    return total;
}
