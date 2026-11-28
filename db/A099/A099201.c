/*
 * A099201  A bisection of A002807.
 * https://oeis.org/A099201
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002807(2n+1), where A002807(m) = (m-1)*(m-2)/2 +
 *            m*A002807(m-1) - (m-1)*A002807(m-2), A002807(0) = A002807(1) =
 *            A002807(2) = 0
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002807_a(idx_t n) {
    seq_t p2 = 0;
    seq_t p1 = 0;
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
    }
    return p1;
}

seq_t a(idx_t n) {
    return A002807_a(2 * n + 1);
}
