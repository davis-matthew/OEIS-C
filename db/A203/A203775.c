/*
 * A203775  Square root of v(2*n+1) / (2*v(2*n)), where v=A203773.
 * https://oeis.org/A203775
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n^2 * Product_{k=1..n-1} (k^2 + n^2) (equals
 *            sqrt(A203773(2n+1)/(2*A203773(2n))))
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 9, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t m = (seq_t)n;
    seq_t n2 = m * m;
    seq_t r = n2;
    for (seq_t k = 1; k < m; ++k) {
        r *= (k * k + n2);
    }
    return r;
}
