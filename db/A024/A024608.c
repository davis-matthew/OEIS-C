/*
 * A024608  Positions of even numbers in A003136.
 * https://oeis.org/A024608
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th even term in A003136 (search: scan
 *            Loeschian numbers 0,1,3,4,...; index 1 = 0)
 * Range:     u8 n <= 26, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A003136_is_loeschian(seq_t m) {
    if (m == 0) return 1;
    seq_t n = m;
    for (seq_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            if (p % 3 == 2) {
                seq_t e = 0;
                while (n % p == 0) {
                    e++;
                    n /= p;
                }
                if (e % 2 != 0) return 0;
            } else {
                while (n % p == 0) n /= p;
            }
        }
    }
    if (n > 1 && n % 3 == 2) return 0;
    return 1;
}

seq_t a(idx_t n) {
    seq_t pos = 0;
    seq_t val = 0;
    idx_t found = 0;
    while (1) {
        if (A003136_is_loeschian(val)) {
            pos++;
            if (val % 2 == 0) {
                found++;
                if (found == n) return pos;
            }
        }
        val++;
    }
}
