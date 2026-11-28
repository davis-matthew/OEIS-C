/*
 * A079401  Partial sums of A079399.
 * https://oeis.org/A079401
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A079399(k), where A079399(k) = sum of
 *            dots[d] over decimal digits d of k, dots = {3,1,2,2,3,2,3,4,3,2}
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A079399_a(idx_t n) {
    static const seq_t dots[10] = {3,1,2,2,3,2,3,4,3,2};
    seq_t sum = 0;
    if (n == 0) return dots[0];
    idx_t tmp = n;
    while (tmp != 0) {
        idx_t d = tmp % 10;
        sum += dots[d];
        tmp /= 10;
    }
    return sum;
}

seq_t a(idx_t n) {
    seq_t total = 0;
    for (idx_t k = 0; k <= n; k++) {
        total += A079399_a(k);
    }
    return total;
}
