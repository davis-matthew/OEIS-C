/*
 * A091547  Row sums of triangle A091543.
 * https://oeis.org/A091547
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{m=0..n-1} A091543(n,m), with A091543(n,0) = 2^(n-1)
 *            and A091543(n,m) = (1/2)*Product_{j=0..n-m-1} (m*j+2)*(m*j+1)
 *            for 1 <= m <= n-1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 8, u64 n <= 12, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t sum = 1;
    for (idx_t i = 1; i < n; i++) sum *= 2;   /* m = 0 term: 2^(n-1) */
    for (idx_t m = 1; m + 1 <= n - 1 + 1 && m < n; m++) {
        /* j = 0 factor is 2*1/2 = 1, so start at j = 1 */
        seq_t prod = 1;
        for (idx_t j = 1; j + m < n; j++) {
            seq_t t = (seq_t)m * (seq_t)j;
            prod *= (t + 2);
            prod *= (t + 1);
        }
        sum += prod;
    }
    return sum;
}
