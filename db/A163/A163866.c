/*
 * A163866  Partial sums of A007318.
 * https://oeis.org/A163866
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n-1} A007318(j) = (2^r - 1) + Sum_{k=0..m-1}
 *            C(r,k), where n = r(r+1)/2 + m, 0 <= m <= r
 * Range:     u8 n <= 36, u16 n <= 136, u32 n <= 511, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t m = n - r * (r + 1) / 2;

    seq_t total = 1;
    for (idx_t i = 0; i < r; i++)
        total = total * 2;
    total = total - 1;

    seq_t c = 1;
    for (idx_t k = 0; k < m; k++) {
        total += c;
        if (k + 1 < m)
            c = c * (seq_t)(r - k) / (seq_t)(k + 1);
    }
    return total;
}
