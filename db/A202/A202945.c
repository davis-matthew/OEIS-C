/*
 * A202945  v(n+1)/v(n), where v=A203773.
 * https://oeis.org/A202945
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{i=0..n-1} (f(i)^2 + f(n)^2), where f(k) =
 *            floor((k+1)/2); this equals v(n+1)/v(n) with v = A203773
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 7, u64 n <= 11, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t tn = (seq_t)((n + 1) / 2);
    seq_t tn2 = tn * tn;
    seq_t prod = 1;
    for (idx_t i = 0; i < n; ++i) {
        seq_t ti = (seq_t)((i + 1) / 2);
        prod *= (ti * ti + tn2);
    }
    return prod;
}
