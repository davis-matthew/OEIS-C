/*
 * A071014  Binomial transform of A002487.
 * https://oeis.org/A071014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} binomial(n-1,k)*A002487(k+2)
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 30, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A071014_stern(uint64_t n) {
    uint64_t x = 1, y = 0;
    while (n > 0) {
        if (n & 1) y += x; else x += y;
        n >>= 1;
    }
    return y;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    idx_t m = n - 1;
    seq_t c = 1;
    seq_t sum = 0;
    for (idx_t k = 0; k <= m; k++) {
        sum += c * (seq_t)A071014_stern((uint64_t)k + 2);
        c = c * (seq_t)(m - k) / (seq_t)(k + 1);
    }
    return sum;
}
