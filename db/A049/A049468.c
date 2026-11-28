/*
 * A049468  Replace each fraction p/q in Farey tree A007305/A007306 with p+2q.
 * https://oeis.org/A049468
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabf
 * Formula:   a(n) = A007305(n) + 2*A007306(n)
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007305_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    idx_t k = n - 1;
    int m = 0;
    while ((k >> (m + 1)) != 0) m++;
    idx_t p = k - ((idx_t)1 << m);
    seq_t ln = 0, ld = 1, rn = 1, rd = 1;
    for (int b = m - 1; b >= 0; b--) {
        seq_t mn = ln + rn, md = ld + rd;
        if ((p >> b) & 1) {
            ln = mn; ld = md;
        } else {
            rn = mn; rd = md;
        }
    }
    return ln + rn;
}

static seq_t A007306_stern(idx_t m) {
    seq_t x = 1, y = 0;
    while (m > 0) {
        if (m & 1) y += x;
        else x += y;
        m >>= 1;
    }
    return y;
}

static seq_t A007306_a(idx_t n) {
    if (n == 0) return 1;
    return A007306_stern(2 * n - 1);
}

seq_t a(idx_t n) {
    return A007305_a(n) + 2 * A007306_a(n);
}
