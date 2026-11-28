/*
 * A156925  FP2 polynomials related to the generating functions of the left
 *          hand columns of the A156920 triangle.
 * https://oeis.org/A156925
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabf, more, uned
 * Formula:   a(n) = coefficient of z^k in FP2(z;L) = C(z)*Product_{m=1..L}
 *            (1-m*z)^(L-m+1), where C(z)=Sum_{j>=0} T(j+L-1,L-1) z^j is the
 *            left hand column o.g.f. of A156920 and row L has degree L(L-1)/2
 *            (rows listed consecutively)
 * Range:     i8 n <= 9, i16 n <= 17, i32 n <= 31, i64 n <= 31, i128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t L = 1, start = 0;
    for (;;) {
        idx_t len = L * (L - 1) / 2 + 1;
        if (n < start + len) break;
        start += len;
        ++L;
    }
    idx_t k = n - start;
    idx_t D = L * (L - 1) / 2;

    seq_t *c = mem_new(seq_t, (size_t)(D + 1));
    seq_t *row = mem_new(seq_t, (size_t)L);
    if (!c || !row) {
        if (c) mem_free(c);
        if (row) mem_free(row);
        return (seq_t)0;
    }

    row[0] = (seq_t)1;
    if (L == 1) c[0] = (seq_t)1;
    for (idx_t r = 1; r <= D + L - 1; ++r) {
        idx_t top = (r < L - 1) ? r : (L - 1);
        for (idx_t m = top; m >= 1; --m) {
            if (m == r) {
                row[m] = (seq_t)1;
            } else {
                row[m] = (seq_t)(m + 1) * row[m] +
                         ((seq_t)2 * (seq_t)r - (seq_t)2 * (seq_t)m + 1) * row[m - 1];
            }
        }
        row[0] = (seq_t)1;
        if (r >= L - 1) c[r - (L - 1)] = row[L - 1];
    }
    if (L >= 2 && D + L - 1 >= 0) {
        /* row 0 case for column L-1 only matters when L==1, handled above */
    }

    for (idx_t m = 1; m <= L; ++m) {
        for (idx_t t = 0; t < L - m + 1; ++t) {
            for (idx_t j = D; j >= 1; --j)
                c[j] -= (seq_t)m * c[j - 1];
        }
    }

    seq_t res = c[k];
    mem_free(c);
    mem_free(row);
    return res;
}
