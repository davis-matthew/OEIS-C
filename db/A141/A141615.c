/*
 * A141615  Inverse binomial transform of A120070.
 * https://oeis.org/A141615
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{k=0..n} (-1)^(n+k)*binomial(n,k)*A120070(k+2), where
 *            A120070(j) (offset 2) lists m^2 - r^2 by rows m>=2, r=1..m-1
 * Range:     i8 n <= 7, i16 n <= 13, i32 n <= 29, i64 n <= 60, i128 n <= 124,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    seq_t c = 1;            /* binomial(n,k) */
    seq_t m = 2, r = 1;     /* triangle row and column for term k */
    idx_t k;
    for (k = 0; k <= n; k++) {
        seq_t b = m * m - r * r;
        seq_t term = c * b;
        if (((n + k) & 1) != 0)
            sum -= term;
        else
            sum += term;
        if (k < n) {
            c = c * (seq_t)(n - k) / (seq_t)(k + 1);
        }
        r++;
        if (r == m) {
            m++;
            r = 1;
        }
    }
    return sum;
}
