/*
 * A186363  Triangle read by rows: T(n,k) is the number of cycle-up-down
 *          permutations of {1,2,...,n} having k fixed points (0 <= k <= n). A
 *          permutation is said to be cycle-up-down if it is a product of
 *          up-down cycles. A cycle (b(1), b(2), ...) is said to be up-down
 *          if, when written with its smallest element...
 * https://oeis.org/A186363
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = binomial(n,k)*A186364(n-k); e.g.f. exp((x-1)z)/(1-sin
 *            z). A186364: d(0)=1, d(1)=0, d(m) = (-1)^m + Sum_{odd j=1..m}
 *            (-1)^((j-1)/2)*binomial(m,j)*d(m-j). The triangle is read by
 *            rows: a(n) = T(r,k) with r(r+1)/2 <= n < (r+1)(r+2)/2 and k = n
 *            - r(r+1)/2
 * Range:     u8 n <= 27, u16 n <= 54, u32 n <= 65, u64 n <= 65, u128 n <= 65,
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
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t w = r + 1;

    seq_t *P = mem_new(seq_t, w * w);
    seq_t *D = mem_new(seq_t, w);

    for (idx_t m = 0; m <= r; m++) {
        P[m * w + 0] = 1;
        for (idx_t j = 1; j <= m; j++) {
            seq_t v = P[(m - 1) * w + (j - 1)];
            if (j <= m - 1) v += P[(m - 1) * w + j];
            P[m * w + j] = v;
        }
    }

    for (idx_t m = 0; m <= r; m++) {
        if (m == 0) { D[0] = 1; continue; }
        if (m == 1) { D[1] = 0; continue; }
        seq_t pos = (m % 2 == 0) ? 1 : 0;
        seq_t neg = (m % 2 == 1) ? 1 : 0;
        for (idx_t j = 1; j <= m; j += 2) {
            seq_t term = P[m * w + j] * D[m - j];
            if (((j - 1) / 2) % 2 == 0) pos += term;
            else neg += term;
        }
        D[m] = pos - neg;
    }

    seq_t res = P[r * w + k] * D[r - k];
    mem_free(P);
    mem_free(D);
    return res;
}
