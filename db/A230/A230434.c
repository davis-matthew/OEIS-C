/*
 * A230434  Magic numbers of nucleons. Another version of A018226, with 34
 *          inserted.
 * https://oeis.org/A230434
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = A018226(n) for n <= 4, a(5) = 34, a(n) = A018226(n-1) for
 *            6 <= n <= 8; A018226(m) = m(m+1)(m+2)/3 for m <= 3, m(m^2+5)/3
 *            for m >= 4. Finite sequence: returns 0 for n > 8
 * Range:     u8 n <= 8, u16 n <= 8, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A018226_a(idx_t n) {
    seq_t N = (seq_t)n;
    if (n <= 3) {
        return N * (N + 1) * (N + 2) / 3;
    } else {
        return N * (N * N + 5) / 3;
    }
}

seq_t a(idx_t n) {
    if (n < 1 || n > 8) return 0;
    if (n <= 4) return A018226_a(n);
    if (n == 5) return (seq_t)34;
    return A018226_a(n - 1);
}
