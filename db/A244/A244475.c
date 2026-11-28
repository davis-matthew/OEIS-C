/*
 * A244475  5th-largest term in the n-th row of Stern's diatomic triangle
 *          A002487.
 * https://oeis.org/A244475
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, more
 * Formula:   conjectured g.f.
 *            -x^3*(x^14+x^13+x^12+2*x^11+3*x^10+5*x^9+8*x^8+x^7+3*x^6+3*x^5+2*x^4+4*x^3+5*x^2+2*x+1)/(x^2+x-1);
 *            i.e. a(n) = a(n-1) + a(n-2) + c(n-3), c =
 *            1,2,5,4,2,3,3,1,8,5,3,2,1,1,1 (zero after), a(1)=a(2)=0
 * Range:     u8 n <= 11, u16 n <= 22, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    static const int c[15] = {1, 2, 5, 4, 2, 3, 3, 1, 8, 5, 3, 2, 1, 1, 1};
    seq_t p2 = 0, p1 = 0, cur = 0;
    idx_t k;
    if (n < 3) return 0;
    for (k = 0; k <= n - 3; k++) {
        cur = p1 + p2;
        if (k < 15) cur += (seq_t)c[k];
        p2 = p1;
        p1 = cur;
    }
    return cur;
}
