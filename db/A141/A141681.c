/*
 * A141681  The matrix inverse of the triangle A141680.
 * https://oeis.org/A141681
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   inverse of lower-triangular T(n,m) = (n/m)*binomial(n,m) if m |
 *            n else 0 (A141680); computed as T(n,n)=1, T(n,k) =
 *            -Sum_{j=k+1..n, k|j} T(n,j)*A141680(j,k)
 * Range:     i8 n <= 15, i16 n <= 66, i32 n <= 190, i64 n <= 780,
 *            i128 n <= 2556, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n) r++;
    idx_t k0 = n - (r - 1) * r / 2;   /* column, 1-based */

    seq_t *B = mem_new(seq_t, r + 1);
    B[r] = 1;
    for (idx_t k = r; k-- > k0;) {
        if (k == 0) break;
        seq_t s = 0;
        for (idx_t j = 2 * k; j <= r; j += k) {
            if (B[j] == 0) continue;
            seq_t t = binomial(j, k) * (seq_t)(j / k);
            s += B[j] * t;
        }
        B[k] = -s;
    }
    seq_t res = B[k0];
    mem_free(B);
    return res;
}
