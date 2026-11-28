/*
 * A023544  Convolution of natural numbers with A014306.
 * https://oeis.org/A023544
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (n-k+1)*A014306(k), where A014306(k) = 0 if
 *            k is a tetrahedral number m(m+1)(m+2)/6, else 1. Equivalently
 *            a(n) = (n+1)(n+2)/2 - Sum_{m>=0, T(m)<=n} (n+1-T(m))
 * Range:     u8 n <= 24, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t N = (seq_t)n;
    seq_t res = (N + 1) * (N + 2) / 2;
    seq_t m = 0;
    for (;;) {
        seq_t T = m * (m + 1) * (m + 2) / 6;
        if (T > N) break;
        res -= (N + 1 - T);
        m++;
    }
    return res;
}
