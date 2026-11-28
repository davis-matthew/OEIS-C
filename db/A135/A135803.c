/*
 * A135803  Sixth column (k=5) of triangle A134832 (circular succession
 *          numbers).
 * https://oeis.org/A135803
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = binomial(n+5,5)*A000757(n), A000757(n) =
 *            (n-2)*A000757(n-1) + (n-1)*A000757(n-2) - (-1)^n, A000757(0)=1,
 *            A000757(1)=0, A000757(2)=0
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 31,
 *            big any n
 * Validated: full, pass, 445 terms through n = 444 (2026-11-26)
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
    seq_t c = 1;
    for (idx_t i = 1; i <= 5; i++) {
        c = c * ((seq_t)n + (seq_t)i) / (seq_t)i;
    }
    return c * A000757_a(n);
}
