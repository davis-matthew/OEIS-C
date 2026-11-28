/*
 * A336244  Triangle read by rows: row n gives coefficients T(n,k), in
 *          descending powers of m, of a polynomial Q_n(m) (of degree n - 1)
 *          in an expression for the number of subdivisions A(m,n) of a grid
 *          with two rows.
 * https://oeis.org/A336244
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Q_1(m)=1, Q_n(m) = (n-1)*(Q_(n-1)(m) + Sum_{i=1..m} Q_(n-1)(i));
 *            T(n,k) = coefficient of m^(n-k) in Q_n(m). Done in the binomial
 *            basis: Q_n = Sum_j c_j*C(m,j), c'_0=(n-1)*c_0,
 *            c'_j=(n-1)*(2*c_j+c_(j-1)); converted to powers of m with
 *            Stirling numbers of the first kind
 * Range:     u8 n <= 11, u16 n <= 18, u32 n <= 40, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - r * (r - 1) / 2;
    idx_t e = r - k;               /* exponent of m */
    size_t R = (size_t)r;

    seq_t *c = mem_new(seq_t, R + 1);
    seq_t *d = mem_new(seq_t, R + 1);
    c[0] = 1;
    for (idx_t q = 2; q <= r; ++q) {
        for (idx_t j = 0; j < q; ++j) {
            seq_t cj  = (j < q - 1) ? c[j] : (seq_t)0;
            seq_t cj1 = (j > 0) ? c[j - 1] : (seq_t)0;
            if (j == 0) d[j] = (seq_t)(q - 1) * cj;
            else d[j] = (seq_t)(q - 1) * (cj + cj + cj1);
        }
        for (idx_t j = 0; j < q; ++j) c[j] = d[j];
    }

    /* Stirling numbers of the first kind (signed), s[j][e], j<r */
    size_t dim = R + 1;
    seq_t *s = mem_new(seq_t, dim * dim);
    s[0] = 1;
    for (size_t j = 0; j + 1 < R; ++j) {
        for (size_t x = 0; x <= j + 1; ++x) {
            seq_t v = (seq_t)0;
            if (x > 0) v = v + s[j * dim + (x - 1)];
            v = v - (seq_t)j * s[j * dim + x];
            s[(j + 1) * dim + x] = v;
        }
    }

    seq_t F = 1;
    for (idx_t i = 2; i < r; ++i) F = F * (seq_t)i;

    seq_t total = 0;
    for (idx_t j = e; j < r; ++j) {
        seq_t f = 1;
        for (idx_t i = j + 1; i < r; ++i) f = f * (seq_t)i;
        total = total + c[j] * s[(size_t)j * dim + (size_t)e] * f;
    }
    seq_t res = total / F;

    mem_free(c);
    mem_free(d);
    mem_free(s);
    return res;
}
