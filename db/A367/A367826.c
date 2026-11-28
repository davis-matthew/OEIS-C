/*
 * A367826  Antidiagonal sums of A367824.
 * https://oeis.org/A367826
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, base, look
 * Formula:   a(n) = Sum_{k=0..n} A367824(n-k,k), where A367824(r,c) =
 *            numerator of (rev(r)-c)/(r+c), with A(0,0)=1
 * Range:     i8 n <= 16, i16 n <= 196, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd, reverse_digits_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/reverse_digits_idx.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    seq_t total = 0;
    seq_t den = (seq_t)n;
    for (idx_t k = 0; k <= n; k++) {
        idx_t r = n - k;
        seq_t num = (seq_t)reverse_digits_idx(r) - (seq_t)k;
        seq_t absn = num >= 0 ? num : -num;
        seq_t g = gcd(absn, den);
        total += num / g;
    }
    return total;
}
