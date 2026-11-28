/*
 * A213620  Triangle read by rows, coefficients of the Euler polynomials
 *          E_{n}(x) times A006519(n+1) in descending order of powers.
 * https://oeis.org/A213620
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n(n+1)/2 + j) = [x^(r-j)] A006519(r+1)*E_r(x), 0<=j<=r, with
 *            E_r(x)=Sum_{k} C(r,k)*E_{r-k}(0)*x^k, E_m(0)=f_m/2^m, 2*f_m =
 *            -Sum_{k<m} C(m,k)*2^(m-k)*f_k, f_0=1
 * Range:     i8 n <= 34, i16 n <= 71, i32 n <= 71, i64 n <= 71, i128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((idx_t)(r + 1) * (r + 2) / 2 <= n) r++;
    idx_t j = n - r * (r + 1) / 2;
    size_t R = (size_t)r;

    seq_t *P = mem_new(seq_t, R + 2);
    seq_t *f = mem_new(seq_t, R + 2);
    P[0] = 1;
    f[0] = 1;
    for (size_t m = 1; m <= R; m++) {
        /* update Pascal row to row m */
        for (size_t k = m; k >= 1; k--) {
            P[k] = P[k] + P[k - 1];
        }
        if (m <= R) {
            seq_t s = 0;
            for (size_t k = 0; k < m; k++) {
                s += P[k] * ((seq_t)1 << (m - k)) * f[k];
            }
            f[m] = -s / 2;
        }
    }
    seq_t low = (seq_t)(r + 1);
    low = low & (-low);
    size_t J = (size_t)j;
    seq_t res = P[J] * f[J] * low / ((seq_t)1 << J);
    mem_free(P);
    mem_free(f);
    return res;
}
