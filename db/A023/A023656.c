/*
 * A023656  Convolution of (F(2), F(3), F(4), ...) and A014306.
 * https://oeis.org/A023656
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = a(n-1) + a(n-2) + A014306(n) + A014306(n-1), a(0) = a(-1)
 *            = 0 (a(n) = Sum_{k=1..n} F(n-k+2)*A014306(k))
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t p1 = 0, p2 = 0, cur = 0;
    idx_t prevA = 0; /* A014306(0) = 0 */
    idx_t m = 1;
    idx_t t = 1; /* tetrahedral(m) */
    for (idx_t k = 1; k <= n; k++) {
        while (t < k) {
            m++;
            t = m * (m + 1) / 2;
            t = t * (m + 2) / 3;
        }
        idx_t A = (t == k) ? 0 : 1;
        cur = p1 + p2 + (seq_t)A + (seq_t)prevA;
        p2 = p1;
        p1 = cur;
        prevA = A;
    }
    return cur;
}
