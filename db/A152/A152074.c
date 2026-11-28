/*
 * A152074  Rows sums of triangle A152072.
 * https://oeis.org/A152074
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n} (q+1)^r * q^(k-r), where q = floor(n/k), r =
 *            n mod k (row sums of A152072)
 * Range:     u8 n <= 11, u16 n <= 25, u32 n <= 54, u64 n <= 114,
 *            u128 n <= 235, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static seq_t A152074_pow(seq_t base, idx_t e) {
    seq_t res = (seq_t)1;
    while (e) {
        if (e & 1u) res = res * base;
        e >>= 1;
        if (e) base = base * base;
    }
    return res;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t sum = (seq_t)0;
    for (idx_t k = 1; k <= n; k++) {
        idx_t q = n / k;
        idx_t r = n % k;
        seq_t t = A152074_pow((seq_t)(q + 1), r) * A152074_pow((seq_t)q, k - r);
        sum += t;
    }
    return sum;
}
