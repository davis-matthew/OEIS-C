/*
 * A135806  Ninth column (k=8) of triangle A134832 (circular succession
 *          numbers).
 * https://oeis.org/A135806
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = binomial(n+8,8)*A000757(n), n>=0, with A000757(n) =
 *            (n-2)*A000757(n-1) + (n-1)*A000757(n-2) - (-1)^n, A000757(0)=1,
 *            A000757(1)=0, A000757(2)=0
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 17, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 442 terms through n = 441 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000757_a(idx_t n) {
    if (n == 0) return 1;
    if (n == 1) return 0;
    if (n == 2) return 0;

    seq_t a_prev2 = 0;
    seq_t a_prev1 = 0;

    for (idx_t i = 3; i <= n; i++) {
        seq_t a_i = (seq_t)(i - 2) * a_prev1 + (seq_t)(i - 1) * a_prev2;
        if (i & 1) {
            a_i = a_i + 1;
        } else {
            a_i = a_i - 1;
        }
        a_prev2 = a_prev1;
        a_prev1 = a_i;
    }
    return a_prev1;
}

seq_t a(idx_t n) {
    seq_t d = A000757_a(n);
    if (d == 0) return 0;
    seq_t b = 1;
    for (idx_t i = 1; i <= 8; i++) {
        b = b * ((seq_t)n + (seq_t)i) / (seq_t)i;
    }
    return b * d;
}
