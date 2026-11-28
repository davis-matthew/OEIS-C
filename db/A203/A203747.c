/*
 * A203747  v(n+1)/v(n), where v=A203746.
 * https://oeis.org/A203747
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{i=1..n} (F(i)^2 + F(n+1)^2), F=A000045 (the
 *            ratio v(n+1)/v(n), v=A203746)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 7, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    /* F(n+1) */
    seq_t p = 1, q = 1; /* F(1), F(2) */
    for (idx_t i = 1; i < n; i++) {
        seq_t t = p + q;
        p = q;
        q = t;
    }
    /* now q = F(n+1) */
    seq_t sq = q * q;
    seq_t result = 1;
    seq_t f0 = 1, f1 = 1; /* F(1), F(2) */
    for (idx_t i = 1; i <= n; i++) {
        result = result * (f0 * f0 + sq);
        seq_t t = f0 + f1;
        f0 = f1;
        f1 = t;
    }
    return result;
}
