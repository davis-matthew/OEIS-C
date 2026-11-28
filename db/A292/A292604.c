/*
 * A292604  Triangle read by rows, coefficients of generalized Eulerian
 *          polynomials F_{2}(x).
 * https://oeis.org/A292604
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   F_{2;n}(x) = Sum_{k=1..n} A241171(n,k)*(x-1)^(n-k),
 *            F_{2;0}(x)=1; a(n) = coefficient of x^j in row r (r(r+1)/2 <=
 *            n), A241171(n,k)=k*(2k-1)*A241171(n-1,k-1)+k^2*A241171(n-1,k),
 *            A241171(n,1)=1
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t j = n - r * (r + 1) / 2;
    if (r == 0) return (seq_t)1;

    size_t sz = (size_t)r + 2;
    seq_t *T = mem_new(seq_t, sz);
    seq_t *q = mem_new(seq_t, sz);

    /* row r of A241171 */
    for (idx_t m = 1; m <= r; ++m) {
        for (idx_t k = m; k >= 2; --k) {
            seq_t m1 = (seq_t)k * ((seq_t)2 * (seq_t)k - 1);
            seq_t m2 = (seq_t)k * (seq_t)k;
            T[k] = m1 * T[k - 1] + m2 * T[k];
        }
        T[1] = 1;
    }

    /* Horner in y = x-1 */
    idx_t deg = 0; /* q empty (zero poly) */
    for (idx_t k = 1; k <= r; ++k) {
        if (k > 1) {
            for (idx_t i = deg + 1; i >= 1; --i) {
                q[i] = q[i - 1] - q[i];
            }
            q[0] = (seq_t)0 - q[0];
            deg++;
        }
        q[0] = q[0] + T[k];
    }

    seq_t res = (j <= r) ? q[j] : (seq_t)0;
    mem_free(T);
    mem_free(q);
    return res;
}
