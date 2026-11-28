/*
 * A134689  Successive digits of the numbers A001065(n).
 * https://oeis.org/A134689
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = n-th digit (0-indexed) of the concatenation of the
 *            decimal digits of A001065(1), A001065(2), A001065(3), ...;
 *            A001065(k) = sigma(k) - k; computed by scanning successive terms
 * Range:     u8 n <= 265, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A001065_a(idx_t n) {
    seq_t sum = 0;
    for (idx_t i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            if (i < n) {
                sum += (seq_t)i;
            }
            idx_t complement = n / i;
            if (complement < n && complement != i) {
                sum += (seq_t)complement;
            }
        }
    }
    return sum;
}

seq_t a(idx_t n) {
    idx_t pos = n;
    for (idx_t k = 1;; k++) {
        seq_t v = A001065_a(k);
        idx_t d = 1;
        seq_t t = v;
        while (t >= 10) {
            t /= 10;
            d++;
        }
        if (pos < d) {
            idx_t shift = d - 1 - pos;
            while (shift > 0) {
                v /= 10;
                shift--;
            }
            return v % 10;
        }
        pos -= d;
    }
}
