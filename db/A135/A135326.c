/*
 * A135326  Sum of all n-digit terms of A005043.
 * https://oeis.org/A135326
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = Sum of all Riordan numbers R(k) with 10^(n-1) <= R(k) <
 *            10^n, where R(k) = (k-1)*(2*R(k-1) + 3*R(k-2))/(k+1), R(0) = 1,
 *            R(1) = 0
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 9, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n) {
    seq_t lo = 1, hi = 10;
    for (idx_t i = 1; i < n; i++) {
        lo *= 10;
        hi *= 10;
    }
    seq_t p1 = 0, p2 = 0, sum = 0;
    idx_t cap = 3 * n + 30;
    for (idx_t k = 0; k <= cap; k++) {
        seq_t t;
        if (k == 0) {
            t = 1;
        } else if (k == 1) {
            t = 0;
        } else {
            idx_t g = (k & 1) ? 2 : 1;
            seq_t p = (seq_t)((k - 1) / g);
            seq_t m = (seq_t)((k + 1) / g);
            seq_t q1 = p1 / m, r1 = p1 % m;
            seq_t q2 = p2 / m, r2 = p2 % m;
            seq_t q = 2 * q1 + 3 * q2 + (2 * r1 + 3 * r2) / m;
            t = p * q;
        }
        if (k >= 2 && t >= hi) break;
        if (k >= 7 && t / 2 < p1) break; /* overflow guard (wrapped value) */
        if (t >= lo && t < hi) sum += t;
        p2 = p1;
        p1 = t;
    }
    return sum;
}
