/*
 * A109978  Inverse binomial transform of number-theoretic triangle A109974.
 * https://oeis.org/A109978
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, sign, tabl
 * Formula:   T(n,k) = Sum_{j=1..n}
 *            (-1)^(n-j)*binomial(n-1,j-1)*[k<=j]*sigma_{k-1}(j-k+1); a(n)
 *            reads the triangle by rows, with row n having n terms
 * Range:     i8 n <= 36, i16 n <= 66, i32 n <= 66, i64 n <= 66, i128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A109978_sigma(idx_t p, idx_t m) {
    seq_t s = 0;
    for (idx_t d = 1; d <= m; d++) {
        if (m % d == 0) {
            seq_t pw = 1;
            for (idx_t i = 0; i < p; i++) pw *= (seq_t)d;
            s += pw;
        }
    }
    return s;
}

seq_t a(idx_t n) {
    idx_t r = 1, rem = n;
    while (rem > r) { rem -= r; r++; }
    idx_t k = rem;
    seq_t res = 0;
    seq_t b = 1; /* binomial(r-1, j-1) */
    for (idx_t j = 1; j <= r; j++) {
        if (j >= k) {
            seq_t term = b * A109978_sigma(k - 1, j - k + 1);
            if ((r - j) & 1) res -= term;
            else res += term;
        }
        if (j < r) b = b * (seq_t)(r - j) / (seq_t)j;
    }
    return res;
}
