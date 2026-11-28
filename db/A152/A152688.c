/*
 * A152688  Partial products of A152687.
 * https://oeis.org/A152688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{k=1..n} A152687(k), where A152687(k) =
 *            Product_{j=1..k} Product_{i=1..j} Product_{m=1..i} F(m),
 *            F(1)=F(2)=1, F(m+1)=F(m)+F(m-1)
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t p1 = 1, p2 = 1, p3 = 1, res = 1;
    seq_t f0 = 1, f1 = 1;
    for (idx_t i = 1; i <= n; ++i) {
        p1 *= f0;
        p2 *= p1;
        p3 *= p2;
        res *= p3;
        seq_t t = f0 + f1;
        f0 = f1;
        f1 = t;
    }
    return res;
}
