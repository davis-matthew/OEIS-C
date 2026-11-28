/*
 * A120721  Partial sums of A079645.
 * https://oeis.org/A120721
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A079645(j); A079645 lists k*m for k=1,2,...,
 *            m=k^2..k^2+3k+3 (3k+4 terms per k); summed block by block
 * Range:     u8 n <= 19, u16 n <= 170, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t total = 0;
    idx_t r = n;
    for (idx_t k = 1; r > 0; ++k) {
        idx_t cnt = 3 * k + 4;
        idx_t t = (r < cnt) ? r : cnt;
        seq_t K = (seq_t)k;
        seq_t T = (seq_t)t;
        seq_t s = T * K * K + T * (T - 1) / 2;
        total += K * s;
        r -= t;
    }
    return total;
}
