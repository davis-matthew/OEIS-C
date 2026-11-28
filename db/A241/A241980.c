/*
 * A241980  Number of endofunctions on [n] where all cycle lengths are equal.
 * https://oeis.org/A241980
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n} C(n-1,j-1) * n^(n-j) * A005225(j), with a(0)
 *            = 1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 16, u128 n <= 27,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A005225_a(idx_t n) {
    seq_t result = 0;
    for (idx_t k = 1; k <= n; k++) {
        if (n % k != 0) continue;
        idx_t m = n / k;
        seq_t term = 1;
        for (idx_t j = 1; j <= m; j++) {
            for (idx_t i = 1; i < k; i++) {
                term *= (seq_t)(j * k - i);
            }
        }
        result += term;
    }
    return result;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    seq_t total = 0;
    seq_t c = 1;   /* C(n-1, j-1), starting at j = n */
    seq_t p = 1;   /* n^(n-j) */
    for (idx_t j = n; j >= 1; j--) {
        total += c * p * A005225_a(j);
        if (j > 1) {
            /* C(n-1, j-2) = C(n-1, j-1) * (j-1) / (n-j+1) */
            c = c * (seq_t)(j - 1) / (seq_t)(n - j + 1);
            p *= (seq_t)n;
        }
    }
    return total;
}
