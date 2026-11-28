/*
 * A203678  v(n+1)/v(n), where v=A203677.
 * https://oeis.org/A203678
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{i=1..n} (i^4 + (n+1)^4) [= v(n+1)/v(n), v =
 *            A203677, v(n) = Product_{1<=i<j<=n} (i^4+j^4)]
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 5, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t m = (seq_t)n + 1;
    seq_t m2 = m * m;
    seq_t m4 = m2 * m2;
    seq_t result = 1;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t i2 = (seq_t)i * (seq_t)i;
        result *= (i2 * i2 + m4);
    }
    return result;
}
