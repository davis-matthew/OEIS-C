/*
 * A195833  Triangle read by rows with T(n,k) = n - A195313(k), n>=1, k>=1, if
 *          (n - A195313(k))>=0.
 * https://oeis.org/A195833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(r,k) = r - A195313(k) for k>=1 with A195313(k) <= r (rows
 *            r>=1), read by rows; A195313(k) = m*(11*m-9)/2, m = 1,-1,2,-2,
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A195313_g(idx_t k) {
    idx_t t = (k + 1) / 2;
    if (k & 1) {
        return t * (11 * t - 9) / 2;
    } else {
        return t * (11 * t + 9) / 2;
    }
}

seq_t a(idx_t n) {
    idx_t cum = 0;
    idx_t r = 0;
    idx_t len = 0;
    for (;;) {
        ++r;
        while (A195313_g(len + 1) <= r) ++len;
        if (cum + len >= n) break;
        cum += len;
    }
    idx_t k = n - cum;
    return (seq_t)(r - A195313_g(k));
}
