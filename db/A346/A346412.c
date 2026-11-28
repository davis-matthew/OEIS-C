/*
 * A346412  Triangular array read by rows: T(n,k) is the number of nilpotent n
 *          X n matrices over GF(2) having rank k, 0 <= k <= n-1, n >= 1.
 * https://oeis.org/A346412
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   with m = rank r (column), k = n - r, T(n,r) = 2^(m(m-1)/2) *
 *            GaussianBinomial_2(n,k) * Product_{i=k..n-1} (2^i - 1);
 *            a(n(n-1)/2 + r + 1) = T(n,r), 0 <= r <= n-1
 * Range:     u8 n <= 8, u16 n <= 13, u32 n <= 25, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A346412_pw(idx_t e) {
    seq_t t = 1;
    t <<= e;
    return t;
}

seq_t a(idx_t idx) {
    idx_t n = 1;
    while ((idx_t)(n * (n + 1) / 2) < idx) n++;
    idx_t r = idx - n * (n - 1) / 2 - 1;
    idx_t m = r;
    idx_t k = n - r;
    /* Gaussian binomial [k+m, m]_2, built stepwise (each step exact) */
    seq_t g = 1;
    idx_t i;
    for (i = 1; i <= m; i++) {
        g = g * (A346412_pw(k + i) - 1) / (A346412_pw(i) - 1);
    }
    seq_t p = 1;
    for (i = k; i + 1 <= n; i++) {
        p = p * (A346412_pw(i) - 1);
    }
    seq_t res = g * p;
    idx_t e = m * (m - 1) / 2;
    if (m == 0) e = 0;
    while (e > 0) {
        idx_t c = e > 31 ? 31 : e;
        res <<= c;
        e -= c;
    }
    return res;
}
