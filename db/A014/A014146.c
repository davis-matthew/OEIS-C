/*
 * A014146  Partial sums of A003136.
 * https://oeis.org/A014146
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n+1} A003136(k), partial sums of the Loeschian
 *            numbers (A003136 starts 0, 1, 3, 4, 7, ...); computed by a
 *            search with trial-division membership test
 * Range:     u8 n <= 15, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A014146_is_loeschian(seq_t m) {
    if (m == 0) return 1;
    seq_t n = m;
    for (seq_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            if (p % 3 == 2) {
                int e = 0;
                while (n % p == 0) {
                    e++;
                    n /= p;
                }
                if (e & 1) return 0;
            } else {
                while (n % p == 0) n /= p;
            }
        }
    }
    if (n > 1 && n % 3 == 2) return 0;
    return 1;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    idx_t need = n + 1;
    seq_t sum = 0;
    seq_t val = 0;
    while (count < need) {
        if (A014146_is_loeschian(val)) {
            count++;
            sum += val;
        }
        val++;
    }
    return sum;
}
