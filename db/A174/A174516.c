/*
 * A174516  Partial sums of A002896.
 * https://oeis.org/A174516
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A002896(i), A002896(m) =
 *            C(2m,m)*Sum_{k=0..m} C(m,k)^2*C(2k,k)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 7, u64 n <= 13, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002896_a(idx_t n) {
    seq_t t = (seq_t)1;
    seq_t sum = (seq_t)1;
    seq_t cb = (seq_t)1;
    idx_t k;
    for (k = 0; k < n; k++) {
        t = t * (seq_t)(n - k);
        t = t / (seq_t)(k + 1);
        t = t * (seq_t)(n - k);
        t = t / (seq_t)(k + 1);
        t = t * (seq_t)(2 * (2 * k + 1));
        t = t / (seq_t)(k + 1);
        sum += t;

        cb = cb * (seq_t)(2 * (2 * k + 1));
        cb = cb / (seq_t)(k + 1);
    }
    return cb * sum;
}

seq_t a(idx_t n) {
    seq_t total = (seq_t)0;
    idx_t i;
    for (i = 0; i <= n; i++) {
        total += A002896_a(i);
    }
    return total;
}
