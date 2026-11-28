/*
 * A289896  Number of (undirected) cycles in the n-triangular honeycomb rook
 *          graph.
 * https://oeis.org/A289896
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A002807(k), where A002807(n) = (n-1)*(n-2)/2
 *            + n*A002807(n-1) - (n-1)*A002807(n-2), A002807(0) = A002807(1) =
 *            A002807(2) = 0
 * Range:     u8 n <= 6, u16 n <= 8, u32 n <= 13, u64 n <= 21, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t p2 = 0; /* A002807(i-2) */
    seq_t p1 = 0; /* A002807(i-1) */
    seq_t sum = 0;
    idx_t i;
    if (n <= 2) return (seq_t)0;
    for (i = 3; i <= n; i++) {
        seq_t m1 = (seq_t)(i - 1);
        seq_t m2 = (seq_t)(i - 2);
        seq_t tri;
        seq_t cur;
        if (((i - 1) & 1) == 0)
            tri = (m1 / 2) * m2;
        else
            tri = m1 * (m2 / 2);
        cur = tri + (seq_t)i * p1;
        cur -= m1 * p2;
        p2 = p1;
        p1 = cur;
        sum += cur;
    }
    return sum;
}
