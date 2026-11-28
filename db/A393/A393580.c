/*
 * A393580  a(n) is the largest m <= A002034(n) such that n divides m * ... *
 *          A002034(n).
 * https://oeis.org/A393580
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = largest m <= K=A002034(n) with n | m*(m+1)*...*K;
 *            computed by search using products mod n
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/mulmod_seq.h"

seq_t a(idx_t n_idx) {
    seq_t n = (seq_t)n_idx;
    /* Find K = smallest k with n | k! */
    seq_t f = (seq_t)1 % n;
    seq_t K = 1;
    while (f != 0) {
        K++;
        f = mulmod_seq(f, K % n, n);
    }
    /* Descend from K until the product is divisible by n */
    seq_t prod = (seq_t)1 % n;
    seq_t m = K;
    for (;;) {
        prod = mulmod_seq(prod, m % n, n);
        if (prod == 0) return m;
        m--;
    }
}
