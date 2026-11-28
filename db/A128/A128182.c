/*
 * A128182  Triangle read by rows: A007318 * A128180 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A128182
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=k..n} binomial(n,i) * A128180(i+1,k+1), where
 *            A128180(r,c) = ((2c-1) + (-1)^(r-c)*(2r+1))/4; a(m) = T(r,k), m
 *            = r*(r+1)/2 + k
 * Range:     u8 n <= 37, u16 n <= 123, u32 n <= 472, u64 n <= 1325,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    /* C(r,k) multiplicatively */
    seq_t c = 1;
    for (idx_t j = 1; j <= k; j++) {
        c = c * (seq_t)(r - k + j) / (seq_t)j;
    }
    seq_t pos = 0, neg = 0;
    for (idx_t i = k; i <= r; i++) {
        idx_t d = i - k;
        if ((d & 1) == 0) {
            pos += c * (seq_t)((i + k + 2) / 2);
        } else {
            neg += c * (seq_t)((d + 1) / 2);
        }
        if (i < r) {
            c = c * (seq_t)(r - i) / (seq_t)(i + 1);
        }
    }
    return pos - neg;
}
