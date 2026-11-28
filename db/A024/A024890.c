/*
 * A024890  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A023531, t = A014306.
 * https://oeis.org/A024890
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} s(i)*t(n-i+1), s = A023531 (1 iff i
 *            = m(m+3)/2), t = A014306 (0 iff argument is tetrahedral
 *            m(m+1)(m+2)/6, else 1)
 * Range:     u8 n <= 113, u16 n <= 113, u32 n <= 113, u64 n <= 113,
 *            u128 n <= 113, big any n
 * Validated: partial, pass, 112 terms through n = 113 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A014306_t(idx_t x) {
    unsigned __int128 xx = (unsigned __int128)x;
    for (unsigned __int128 m = 0;; m++) {
        unsigned __int128 v = m * (m + 1) * (m + 2) / 6;
        if (v == xx) return 0;
        if (v > xx) return 1;
    }
}

seq_t a(idx_t n) {
    idx_t k = n / 2;
    seq_t total = 0;
    for (idx_t m = 1;; m++) {
        idx_t i = m * (m + 3) / 2;
        if (i > k) break;
        if (A014306_t(n - i + 1)) total++;
    }
    return total;
}
