/*
 * A381989  E.g.f. A(x) satisfies A(x) = exp(x) * B(x*A(x)^2), where B(x) = 1
 *          + x*B(x)^4 is the g.f. of A002293.
 * https://oeis.org/A381989
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n! * Sum_{k=0..n} (2*k+1)^(n-k) * A002295(k)/(n-k)!, with
 *            A002295(k) = binomial(6k,k)/(5k+1)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 11, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t a381989_c6(idx_t k) {
    /* A002295(k) = binomial(6k,k)/(5k+1) */
    seq_t r = 1;
    idx_t i;
    for (i = 1; i <= k; i++) {
        r = r * ((seq_t)(5 * k) + (seq_t)i) / (seq_t)i;
    }
    return r / ((seq_t)(5 * k) + 1);
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    seq_t ff = 1; /* n!/(n-k)! */
    idx_t k, j;
    for (k = 0; k <= n; k++) {
        if (k > 0) ff = ff * (seq_t)(n - k + 1);
        seq_t pw = 1;
        for (j = 0; j < n - k; j++) pw = pw * (seq_t)(2 * k + 1);
        sum += pw * a381989_c6(k) * ff;
    }
    return sum;
}
