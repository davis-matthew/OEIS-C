/*
 * A144333  Triangle read by rows, A007318 * A144328.
 * https://oeis.org/A144333
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} binomial(n-1,j-1)*A144328(j,k); i.e.
 *            T(n,1) = 2^(n-1), T(n,k) = (k-1)*Sum_{i=k-1..n-1}
 *            binomial(n-1,i) for k>=2 (rows n>=1, k=1..n)
 * Range:     u8 n <= 31, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n) {
    /* find row r (1-based) with r(r-1)/2 < n <= r(r+1)/2 */
    idx_t r = 1;
    idx_t tri = 1; /* r(r+1)/2 */
    while (tri < n) {
        r++;
        tri += r;
    }
    idx_t k = n - (tri - r); /* 1..r */
    idx_t m = r - 1;

    seq_t total = 1;
    for (idx_t i = 0; i < m; i++)
        total = total * 2;
    if (k == 1)
        return total;

    seq_t c = 1, s = 0;
    for (idx_t i = 0; i + 2 <= k; i++) { /* i = 0..k-2 */
        s += c;
        seq_t num = (seq_t)(m - i);
        seq_t den = (seq_t)(i + 1);
        seq_t g = gcd(c, den);
        c = (c / g) * (num / (den / g));
    }
    return (seq_t)(k - 1) * (total - s);
}
