/*
 * A225602  a(n) = A002426(n^2), where A002426 is the central trinomial
 *          coefficients.
 * https://oeis.org/A225602
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002426(n^2), where A002426(m) = ((2*m-1)*A002426(m-1) +
 *            3*(m-1)*A002426(m-2))/m, A002426(0) = A002426(1) = 1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 6, u128 n <= 9,
 *            big any n
 * Validated: full, pass, 46 terms through n = 45 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002426_a(idx_t n) {
    seq_t p2 = 1, p1 = 1;
    idx_t i;
    if (n <= 1) return 1;
    for (i = 2; i <= n; i++) {
        seq_t N = (seq_t)i;
        seq_t q1, r1, q2, r2, c1, c2, cur;
        if (N == 0) break;
        q1 = p1 / N; r1 = p1 % N;
        q2 = p2 / N; r2 = p2 % N;
        c1 = N * 2 - 1;
        c2 = (N - 1) * 3;
        cur = c1 * q1 + c2 * q2 + (c1 * r1 + c2 * r2) / N;
        p2 = p1;
        p1 = cur;
    }
    return p1;
}

seq_t a(idx_t n) {
    return A002426_a(n * n);
}
