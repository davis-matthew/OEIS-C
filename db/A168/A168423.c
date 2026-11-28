/*
 * A168423  Triangle read by rows: expansion of e.g.f. (1 - x)/(exp(t)*(1 -
 *          x*exp(t*(1 - x)))).
 * https://oeis.org/A168423
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Sum_{j=0..n} (-1)^(n-j)*C(n,j)*A123125(j,k); triangle
 *            read by rows, A123125(j,k)=Eulerian E(j,k-1) for j>=1,k>=1,
 *            A123125(0,0)=1, else 0
 * Range:     i8 n <= 24, i16 n <= 49, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) r++;
    idx_t k = n - (r * (r + 1)) / 2;

    seq_t *E = mem_new(seq_t, r + 2);
    E[0] = 1;                      /* Eulerian row 0 convention */
    seq_t sum = 0;
    seq_t c = 1;                   /* C(r, j) */
    for (idx_t j = 0; j <= r; j++) {
        if (j > 0) {
            for (idx_t m = j; ; m--) {
                seq_t v = (seq_t)(m + 1) * E[m];
                if (m > 0) v += (seq_t)(j - m) * E[m - 1];
                E[m] = v;
                if (m == 0) break;
            }
        }
        seq_t aval;
        if (j == 0) aval = (k == 0) ? 1 : 0;
        else if (k == 0) aval = 0;
        else aval = E[k - 1];
        seq_t term = c * aval;
        if (((r - j) & 1) != 0) sum -= term; else sum += term;
        c = c * (seq_t)(r - j) / (seq_t)(j + 1);
    }
    mem_free(E);
    return sum;
}
