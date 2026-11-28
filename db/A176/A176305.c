/*
 * A176305  Triangle T(n,k) = 1 -A002627(k) -A002627(n-k) +A002627(n), read by
 *          rows.
 * https://oeis.org/A176305
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 1 - A002627(k) - A002627(n-k) + A002627(n), read by
 *            rows; A002627(n) = n*A002627(n-1) + 1, A002627(0) = 0
 * Range:     u8 n <= 21, u16 n <= 37, u32 n <= 91, u64 n <= 231,
 *            u128 n <= 595, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A176305_A002627(idx_t n) {
    seq_t result = 0;
    for (idx_t i = 1; i <= n; i++) {
        result = (seq_t)i * result + 1;
    }
    return result;
}

seq_t a(idx_t m) {
    idx_t row = 0;
    idx_t rem = m;
    while (rem > row) {
        rem -= row + 1;
        row++;
    }
    idx_t k = rem;
    seq_t r = (seq_t)1 + A176305_A002627(row);
    r = r - A176305_A002627(k) - A176305_A002627(row - k);
    return r;
}
