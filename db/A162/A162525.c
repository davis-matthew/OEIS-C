/*
 * A162525  Partial sums of magic numbers A018226, divided by 2.
 * https://oeis.org/A162525
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, nonn
 * Formula:   a(n) = binomial(n+3,4) for 1 <= n <= 3; a(n) = 4 + T*(T+5)/6
 *            with T = n(n+1)/2 for n >= 4 (partial sums of A018226 / 2)
 * Range:     u8 n <= 7, u16 n <= 7, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t N = (seq_t)n;
    if (n <= 3) {
        return N * (N + 1) * (N + 2) * (N + 3) / 24;
    }
    seq_t T = N * (N + 1) / 2;
    return 4 + T * (T + 5) / 6;
}
