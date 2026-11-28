/*
 * A227343  Matrix inverse of triangle A227342.
 * https://oeis.org/A227343
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   T(n,0) = A000670(n); for k >= 1, T(n,k) = (1/k)*Sum_{i=1..n}
 *            binomial(n,i)*T(n-i,k-1); a(n) = T(r,k) flattened by rows,
 *            T(0,0) = 1
 * Range:     u8 n <= 14, u16 n <= 35, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;
    idx_t w = r + 1;

    seq_t *B = mem_new(seq_t, w * w);   /* Pascal triangle */
    seq_t *T = mem_new(seq_t, w * w);   /* T[m*w+k] */
    idx_t m, k, i;

    for (m = 0; m <= r; m++) {
        B[m * w] = 1;
        for (i = 1; i <= m; i++)
            B[m * w + i] = B[(m - 1) * w + i - 1] + (i <= m - 1 ? B[(m - 1) * w + i] : (seq_t)0);
    }

    /* column 0: Fubini numbers */
    T[0] = 1;
    for (m = 1; m <= r; m++) {
        seq_t s = 0;
        for (i = 1; i <= m; i++) s += B[m * w + i] * T[(m - i) * w];
        T[m * w] = s;
    }
    for (k = 1; k <= c; k++) {
        for (m = 0; m <= r; m++) {
            seq_t s = 0;
            for (i = 1; i <= m; i++) s += B[m * w + i] * T[(m - i) * w + k - 1];
            T[m * w + k] = s / (seq_t)k;
        }
    }

    seq_t res = T[r * w + c];
    mem_free(B);
    mem_free(T);
    return res;
}
